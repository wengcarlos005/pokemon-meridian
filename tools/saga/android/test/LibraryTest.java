package br.meridian.gba;
import java.io.*; import java.nio.file.*; import java.util.zip.*;
/** javac -d OUT src/.../Library.java test/LibraryTest.java && java -cp OUT br.meridian.gba.LibraryTest */
public class LibraryTest {
    static void is(boolean ok, String what) { if (!ok) throw new AssertionError(what); System.out.println("ok " + what); }
    static byte[] rom(String title, int size) { byte[] b = new byte[size]; byte[] t = title.getBytes(); System.arraycopy(t, 0, b, 0xA0, t.length); b[0xB2] = (byte) 0x96; return b; }
    static String refuses(Library l, byte[] b) throws IOException { try { l.receive(new ByteArrayInputStream(b), "x.gba"); return null; } catch (Library.BadFile e) { return e.getMessage(); } }
    public static void main(String[] a) throws Exception {
        File d = Files.createTempDirectory("lib").toFile(); Library l = new Library(new File(d, "r"), new File(d, "s"));
        is(l.list().equals("[]"), "starts empty");
        is(l.receive(new ByteArrayInputStream(rom("GAME ONE", 1000)), "Jogo \"Um\".gba").equals("{\"name\":\"Jogo \\\"Um\\\"\",\"header\":\"GAME ONE        \"}"), "describes a ROM");
        is(l.list().equals("[]"), "waits for commit"); String id = l.commit("");
        is(l.list().contains("\"rom\":true"), "adds the game");
        l.write(id, "sav", new byte[]{1, 2}); l.write(id, "ss1", new byte[]{3});
        ByteArrayOutputStream z = new ByteArrayOutputStream(); ZipOutputStream o = new ZipOutputStream(z);
        o.putNextEntry(new ZipEntry("leia.txt")); o.write(1); o.putNextEntry(new ZipEntry("p/Jogo 2.GBA")); o.write(rom("GAME ONE", 2000)); o.close();
        is(l.receive(new ByteArrayInputStream(z.toByteArray()), "a.zip").contains("\"Jogo 2\""), "reads a zip");
        is(l.commit(id).equals(id) && l.rom(id).length() == 2000, "updates the game"); is(l.file(id, "sav").length() == 2 && !l.file(id, "ss1").exists(), "an update keeps the save and drops the states");
        is(refuses(l, new byte[5000]) != null && refuses(l, new byte[10]) != null, "refuses other files"); is(refuses(l, rom("BIG", (32 << 20) + 1)).contains("32"), "refuses large files"); is(l.receive(new ByteArrayInputStream(rom("MAX", 32 << 20)), "m.gba") != null, "takes 32 MB");
        l.write(id, "ss0", new byte[]{9}); l.importSave(id, new ByteArrayInputStream(new byte[131088])); is(l.file(id, "sav").length() == 131088 && !l.file(id, "ss0").exists(), "imports a save");
        try { l.importSave(id, new ByteArrayInputStream(new byte[1 << 20])); is(false, "x"); } catch (Library.BadFile e) { is(l.file(id, "sav").length() == 131088, "a wrong save changes nothing"); }
        for (String bad : new String[]{"../x", "", "A"}) try { l.rom(bad); is(false, "x"); } catch (IllegalArgumentException e) { }
        l.remove(id); is(l.list().equals("[]") && !l.rom(id).exists(), "removes everything");
    }
}
