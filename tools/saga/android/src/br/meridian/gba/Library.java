package br.meridian.gba;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.util.zip.*;

/** The games on the phone. ROMs stay out of the backup, saves go in it. Plain Java, so that test/LibraryTest.java runs without Android. */
final class Library {
    static final int MAX_ROM = 32 << 20, MAX_FILE = 4 << 20;
    private final File roms, data, incoming;
    private String incomingName;

    Library(File roms, File data) {
        this.roms = roms; this.data = data; incoming = new File(roms, "incoming.tmp");
        roms.mkdirs(); data.mkdirs();
    }

    static final class BadFile extends IOException { BadFile(String why) { super(why); } }

    /** Copies a .gba, or the first .gba inside a .zip, and describes it. Nothing joins the library before commit(). */
    synchronized String receive(InputStream raw, String name) throws IOException {
        BufferedInputStream in = new BufferedInputStream(raw); in.mark(4);
        boolean zip = in.read() == 'P' && in.read() == 'K'; in.reset();
        InputStream from = in;
        if (zip) {
            ZipInputStream z = new ZipInputStream(in); ZipEntry e;
            do e = z.getNextEntry(); while (e != null && (e.isDirectory() || !e.getName().toLowerCase(Locale.ROOT).endsWith(".gba")));
            if (e == null) throw new BadFile("O zip não tem nenhum arquivo .gba.");
            name = e.getName().substring(e.getName().lastIndexOf('/') + 1); from = z;
        }
        long size = 0;
        try (OutputStream out = new FileOutputStream(incoming)) {
            byte[] b = new byte[65536]; int n;
            while ((n = from.read(b)) > 0) {
                if ((size += n) > MAX_ROM) { out.close(); incoming.delete(); throw new BadFile("O arquivo passa de 32 MB, o limite do GBA."); }
                out.write(b, 0, n);
            }
        }
        String header = header(incoming);
        if (header == null) { incoming.delete(); throw new BadFile("Este arquivo não é um jogo de GBA."); }
        incomingName = name.replaceAll("(?i)\\.(gba|agb|bin|zip)$", "").replaceAll("\\p{Cntrl}", " ").trim();
        if (incomingName.isEmpty()) incomingName = "Jogo";
        return "{\"name\":" + quote(incomingName) + ",\"header\":" + quote(header) + "}";
    }

    /** Title and code of the cartridge, or null when the file is not a GBA ROM: every official header has 0x96, and homebrew without it still starts with an ARM jump. */
    static String header(File f) throws IOException {
        byte[] h = new byte[0xC0];
        try (DataInputStream in = new DataInputStream(new FileInputStream(f))) { in.readFully(h); } catch (EOFException e) { return null; }
        if ((h[0xB2] & 255) != 0x96 && (h[3] & 255) != 0xEA) return null;
        StringBuilder s = new StringBuilder();
        for (int i = 0xA0; i < 0xB0; i++) s.append(h[i] >= 32 && h[i] < 127 ? (char) h[i] : ' ');
        return s.toString();
    }

    /** Puts the received file in the library: as a new game (id empty) or as a new version of one, which keeps its save. */
    synchronized String commit(String id) throws IOException {
        if (!incoming.exists()) throw new BadFile("Escolha o arquivo de novo.");
        boolean fresh = id.isEmpty();
        if (fresh) id = "g" + Long.toString(System.currentTimeMillis(), 36) + Integer.toString(new Random().nextInt(1296), 36);
        Properties p = fresh ? new Properties() : info(id);
        p.setProperty("header", header(incoming)); p.setProperty("name", unique(incomingName, id));
        if (!incoming.renameTo(rom(id))) throw new IOException("O celular não guardou o jogo.");
        if (!fresh) for (File f : files(id)) if (f.getName().contains(".ss")) f.delete(); // states only fit the version that made them
        store(id, p); return id;
    }

    /** Two games never share a name, so their saves never share a file in the folder of copies. */
    private String unique(String name, String id) {
        Set<String> used = new HashSet<>();
        for (String other : ids()) if (!other.equals(id)) try { used.add(info(other).getProperty("name", "").toLowerCase(Locale.ROOT)); } catch (IOException e) { /* broken entry */ }
        String n = name; for (int i = 2; used.contains(n.toLowerCase(Locale.ROOT)); i++) n = name + " (" + i + ")";
        return n;
    }
    synchronized List<String> ids() {
        List<String> l = new ArrayList<>(); File[] all = data.listFiles();
        if (all != null) for (File f : all) if (f.getName().endsWith(".game")) l.add(f.getName().substring(0, f.getName().length() - 5));
        return l;
    }
    synchronized void set(String id, String key, String value) throws IOException { Properties p = info(id); p.setProperty(key, value); store(id, p); }

    synchronized void discard() { incoming.delete(); }

    synchronized void played(String id) { try { Properties p = info(id); p.setProperty("last", "" + System.currentTimeMillis()); store(id, p); } catch (IOException e) { /* only the order of the list */ } }

    synchronized void remove(String id) { rom(id).delete(); for (File f : files(id)) f.delete(); }

    synchronized String list() {
        List<String[]> games = new ArrayList<>();
        File[] all = data.listFiles();
        if (all != null) for (File f : all) if (f.getName().endsWith(".game")) {
            String id = f.getName().substring(0, f.getName().length() - 5);
            try {
                Properties p = info(id); StringBuilder s = new StringBuilder("{\"id\":" + quote(id) + ",\"name\":" + quote(p.getProperty("name", "Jogo")) + ",\"header\":" + quote(p.getProperty("header", "")));
                s.append(",\"rom\":").append(rom(id).exists()).append(",\"last\":").append(Long.parseLong(p.getProperty("last", "0"))).append(",\"files\":{");
                String comma = "";
                for (File g : files(id)) if (!g.getName().endsWith(".game")) { s.append(comma).append(quote(g.getName().substring(id.length() + 1))).append(':').append(g.lastModified()); comma = ","; }
                games.add(new String[]{p.getProperty("last", "0"), s.append("}}").toString()});
            } catch (IOException | RuntimeException e) { /* a broken entry does not hide the others */ }
        }
        Collections.sort(games, new Comparator<String[]>() { public int compare(String[] a, String[] b) { return Long.compare(Long.parseLong(b[0]), Long.parseLong(a[0])); } });
        StringBuilder s = new StringBuilder("["); for (String[] g : games) s.append(s.length() > 1 ? "," : "").append(g[1]);
        return s.append("]").toString();
    }

    File rom(String id) { return new File(roms, check(id) + ".gba"); }
    /** kind: sav, or ss0 to ss9 for the states. */
    File file(String id, String kind) {
        if (!kind.matches("sav|ss[0-9]")) throw new IllegalArgumentException(kind);
        return new File(data, check(id) + "." + kind);
    }

    /** The old file stays whole until the new one is complete, even if the battery dies here. */
    synchronized void write(String id, String kind, byte[] bytes) throws IOException {
        if (bytes.length == 0 || bytes.length > MAX_FILE) throw new BadFile("Este arquivo não é um save.");
        replace(file(id, kind), bytes);
    }

    synchronized void importSave(String id, InputStream in) throws IOException {
        byte[] b = readAll(in, (128 << 10) + 1024);
        if (b.length < 512) throw new BadFile("Este arquivo não é um save de GBA.");
        write(id, "sav", b); file(id, "ss0").delete(); // the point where the game stopped belongs to the old save
    }

    static byte[] readAll(InputStream in, int max) throws IOException {
        ByteArrayOutputStream out = new ByteArrayOutputStream(); byte[] b = new byte[65536]; int n;
        while ((n = in.read(b)) > 0) { out.write(b, 0, n); if (out.size() > max) throw new BadFile("Este arquivo não é um save de GBA."); }
        return out.toByteArray();
    }

    Properties info(String id) throws IOException {
        Properties p = new Properties();
        try (Reader r = new InputStreamReader(new FileInputStream(new File(data, check(id) + ".game")), StandardCharsets.UTF_8)) { p.load(r); }
        return p;
    }
    private void store(String id, Properties p) throws IOException {
        StringWriter w = new StringWriter(); p.store(w, null); replace(new File(data, check(id) + ".game"), w.toString().getBytes(StandardCharsets.UTF_8));
    }
    private static void replace(File f, byte[] bytes) throws IOException {
        File t = new File(f.getPath() + ".tmp");
        try (FileOutputStream out = new FileOutputStream(t)) { out.write(bytes); out.getFD().sync(); }
        if (!t.renameTo(f)) throw new IOException("O celular não guardou o arquivo.");
    }
    private List<File> files(String id) {
        List<File> l = new ArrayList<>(); File[] all = data.listFiles();
        if (all != null) for (File f : all) if (f.getName().startsWith(check(id) + ".") && !f.getName().endsWith(".tmp")) l.add(f);
        return l;
    }
    private static String check(String id) { if (!id.matches("[a-z0-9]{1,24}")) throw new IllegalArgumentException("id"); return id; }

    static String quote(String s) {
        StringBuilder b = new StringBuilder("\"");
        for (char c : s.toCharArray()) if (c == '"' || c == '\\') b.append('\\').append(c); else if (c < 32 || c == 0x2028 || c == 0x2029 || c == '<') b.append(String.format("\\u%04x", (int) c)); else b.append(c);
        return b.append('"').toString();
    }
}
