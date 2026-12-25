package br.meridian.gba;

import android.content.ContentResolver;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import java.io.*;

/** A folder picked with ACTION_OPEN_DOCUMENT_TREE. */
final class TreeFolder implements Copies.Folder {
    private final ContentResolver files; private final Uri tree;
    TreeFolder(ContentResolver files, Uri tree) { this.files = files; this.tree = tree; }
    private Uri self() { return DocumentsContract.buildDocumentUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree)); }

    String name() {
        try (Cursor c = files.query(self(), new String[]{DocumentsContract.Document.COLUMN_DISPLAY_NAME}, null, null, null)) { return c != null && c.moveToFirst() ? c.getString(0) : null; }
        catch (RuntimeException e) { return null; }
    }
    private Uri find(String file) throws IOException {
        Uri all = DocumentsContract.buildChildDocumentsUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree));
        try (Cursor c = files.query(all, new String[]{DocumentsContract.Document.COLUMN_DOCUMENT_ID, DocumentsContract.Document.COLUMN_DISPLAY_NAME}, null, null, null)) {
            if (c == null) throw new IOException("folder");
            while (c.moveToNext()) if (file.equalsIgnoreCase(c.getString(1))) return DocumentsContract.buildDocumentUriUsingTree(tree, c.getString(0));
            return null;
        } catch (RuntimeException e) { throw new IOException(e); }
    }
    public byte[] read(String file) throws IOException {
        Uri u = find(file); if (u == null) return null;
        try (InputStream in = files.openInputStream(u)) { return Library.readAll(in, Library.MAX_FILE); } catch (RuntimeException e) { throw new IOException(e); }
    }
    public void write(String file, byte[] bytes) throws IOException {
        try {
            Uri u = find(file); if (u == null) u = DocumentsContract.createDocument(files, self(), "application/octet-stream", file);
            if (u == null) throw new IOException("create");
            try (OutputStream out = files.openOutputStream(u, "wt")) { out.write(bytes); }
        } catch (RuntimeException e) { throw new IOException(e); }
    }
    public void rename(String file, String to) throws IOException {
        byte[] old = read(file); if (old != null) write(to, old); // not every folder can rename; the caller writes over the old name next
    }
}
