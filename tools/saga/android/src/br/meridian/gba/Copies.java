package br.meridian.gba;

import java.io.*;
import java.text.SimpleDateFormat;
import java.util.*;

/** Copies of the saves in a folder the person chose, which outlives the app. A file this app did not write itself is never lost: it is renamed first. */
final class Copies {
    /** The folder. find answers null when the file is not there. */
    interface Folder {
        byte[] read(String file) throws IOException;
        void write(String file, byte[] bytes) throws IOException;
        void rename(String file, String to) throws IOException;
    }
    private final Library library; private final Folder folder;
    Copies(Library library, Folder folder) { this.library = library; this.folder = folder; }

    private String file(String id) throws IOException { return library.info(id).getProperty("name", "Jogo").replaceAll("[\\\\/:*?\"<>|]", "_") + ".sav"; }
    private byte[] phone(String id) throws IOException {
        File f = library.file(id, "sav"); if (!f.exists()) return null;
        try (InputStream in = new FileInputStream(f)) { return Library.readAll(in, Library.MAX_FILE); }
    }
    private static String mark(String file, byte[] b) { return file + ":" + b.length + ":" + Arrays.hashCode(b); }

    /** Brings back a save that only the folder has. */
    synchronized boolean restore(String id) throws IOException {
        String f = file(id); byte[] there = folder.read(f);
        if (there == null || phone(id) != null) return false;
        library.importSave(id, new ByteArrayInputStream(there)); library.set(id, "copied", mark(f, there)); return true;
    }
    /** Both sides have a save, they differ, and the one in the folder is not the last copy made here. */
    synchronized boolean conflict(String id) throws IOException {
        String f = file(id); byte[] there = folder.read(f), here = phone(id);
        return there != null && here != null && !Arrays.equals(there, here) && !mark(f, there).equals(library.info(id).getProperty("copied"));
    }
    /** Phone to folder. */
    synchronized void push(String id) throws IOException {
        byte[] here = phone(id); if (here == null) return;
        String f = file(id); byte[] there = folder.read(f);
        if (there == null || !Arrays.equals(there, here)) {
            if (there != null && there.length > 0 && !mark(f, there).equals(library.info(id).getProperty("copied"))) folder.rename(f, dated(f));
            folder.write(f, here);
        }
        library.set(id, "copied", mark(f, here));
    }
    /** Folder to phone; the save that was on the phone stays in the folder under another name. */
    synchronized void pull(String id) throws IOException {
        String f = file(id); byte[] there = folder.read(f), here = phone(id); if (there == null) return;
        if (here != null) folder.write(dated(f), here);
        library.importSave(id, new ByteArrayInputStream(there)); library.set(id, "copied", mark(f, there));
    }
    private String dated(String f) throws IOException {
        String base = f.substring(0, f.length() - 4) + " (" + new SimpleDateFormat("yyyy-MM-dd HH-mm-ss", Locale.ROOT).format(new Date()), n = base + ").sav";
        for (int i = 2; folder.read(n) != null; i++) n = base + " " + i + ").sav";
        return n;
    }
}
