package br.meridian.gba;

import android.app.Activity;
import android.content.*;
import android.database.Cursor;
import android.net.Uri;
import android.os.*;
import android.provider.OpenableColumns;
import android.util.Base64;
import android.view.*;
import android.webkit.*;
import java.io.*;
import java.util.*;

/** A window for assets/index.html, which plays the games. This side keeps the files and talks to the phone. */
public class MainActivity extends Activity {
    // A domain that Android reserves for apps' own files; every request is answered in shouldInterceptRequest.
    static final String HOME = "https://appassets.androidplatform.net/";
    static final int ROM = 1, SAVE_IN = 2, SAVE_OUT = 3;
    private Library library;
    private WebView web;
    private String target = "";
    private Uri waiting;
    private boolean ready;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        library = new Library(new File(getNoBackupFilesDir(), "roms"), new File(getFilesDir(), "saves"));
        if (state != null) target = state.getString("target", "");
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        web = new WebView(this); web.setBackgroundColor(0xff07485b); setContentView(web);
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true); s.setMediaPlaybackRequiresUserGesture(false); s.setAllowFileAccess(false); s.setAllowContentAccess(false); s.setTextZoom(100);
        web.setOverScrollMode(View.OVER_SCROLL_NEVER); web.setVerticalScrollBarEnabled(false);
        web.addJavascriptInterface(new Bridge(), "Native");
        web.setWebViewClient(new Client());
        if (state == null) waiting = shared(getIntent());
        web.loadUrl(HOME + "index.html");
    }

    private final class Client extends WebViewClient {
        @Override public WebResourceResponse shouldInterceptRequest(WebView v, WebResourceRequest r) {
            Uri u = r.getUrl(); String p = u.getPath() == null ? "/" : u.getPath().substring(1);
            if (!u.toString().startsWith(HOME)) return missing();
            try {
                if (p.startsWith("game/")) { // game/<id>/<rom, sav or ss0..ss9>
                    String[] a = p.split("/"); File f = a[2].equals("rom") ? library.rom(a[1]) : library.file(a[1], a[2]);
                    return answer("application/octet-stream", new FileInputStream(f));
                }
                String type = p.endsWith(".html") ? "text/html" : p.endsWith(".js") ? "text/javascript" : p.endsWith(".wasm") ? "application/wasm" : "application/octet-stream";
                return answer(type, getAssets().open(p));
            } catch (IOException | RuntimeException e) { return missing(); }
        }
        private WebResourceResponse answer(String type, InputStream in) {
            return new WebResourceResponse(type, type.startsWith("text/") ? "utf-8" : null, 200, "OK", Collections.singletonMap("Cache-Control", "no-store"), in);
        }
        private WebResourceResponse missing() {
            return new WebResourceResponse("text/plain", "utf-8", 404, "Not Found", Collections.<String, String>emptyMap(), new ByteArrayInputStream(new byte[0]));
        }
        // No @Override on these two: they are newer than the SDK that compiles this, and Android calls them all the same.
        public boolean shouldOverrideUrlLoading(WebView v, WebResourceRequest r) {
            if (r.getUrl().toString().startsWith(HOME)) return false;
            if ("https".equals(r.getUrl().getScheme())) try { startActivity(new Intent(Intent.ACTION_VIEW, r.getUrl())); } catch (ActivityNotFoundException e) { /* no browser */ }
            return true;
        }
        public boolean onRenderProcessGone(WebView v, RenderProcessGoneDetail d) { recreate(); return true; }
    }

    /** What the page can call. These run outside the main thread. */
    private final class Bridge {
        @JavascriptInterface public String list() { return library.list(); }
        @JavascriptInterface public void ready() { runOnUiThread(new Runnable() { public void run() { ready = true; if (waiting != null) { Uri u = waiting; waiting = null; receive(u); } } }); }
        @JavascriptInterface public void played(String id) { library.played(id); }
        @JavascriptInterface public void remove(String id) { library.remove(id); }
        @JavascriptInterface public void discard() { library.discard(); }
        @JavascriptInterface public String commit(String id) { try { return library.commit(id); } catch (IOException e) { tell("error", e.getMessage()); return ""; } }
        @JavascriptInterface public boolean write(String id, String kind, String data) {
            try { library.write(id, kind, Base64.decode(data, Base64.DEFAULT)); return true; } catch (IOException | RuntimeException e) { return false; }
        }
        @JavascriptInterface public void pickRom() { open(new Intent(Intent.ACTION_OPEN_DOCUMENT).setType("*/*"), ROM); }
        @JavascriptInterface public void importSave(String id) { target = id; open(new Intent(Intent.ACTION_OPEN_DOCUMENT).setType("*/*"), SAVE_IN); }
        @JavascriptInterface public void exportSave(String id, String name) { target = id; open(new Intent(Intent.ACTION_CREATE_DOCUMENT).setType("application/octet-stream").putExtra(Intent.EXTRA_TITLE, name + ".sav"), SAVE_OUT); }
        @JavascriptInterface public void leave() { runOnUiThread(new Runnable() { public void run() { moveTaskToBack(true); } }); }
    }

    private void open(final Intent i, final int code) {
        runOnUiThread(new Runnable() { public void run() {
            try { startActivityForResult(i.addCategory(Intent.CATEGORY_OPENABLE), code); } catch (ActivityNotFoundException e) { tell("error", "Este celular não tem um seletor de arquivos."); }
        } });
    }

    @Override protected void onActivityResult(int code, int result, Intent data) {
        if (result != RESULT_OK || data == null || data.getData() == null) return;
        final Uri u = data.getData(); final String id = target;
        if (code == ROM) { if (ready) receive(u); else waiting = u; return; }
        if (code == SAVE_IN) work(new Job() { public void run() throws IOException {
            try (InputStream in = getContentResolver().openInputStream(u)) { library.importSave(id, in); }
            tell("imported", id);
        } });
        if (code == SAVE_OUT) work(new Job() { public void run() throws IOException {
            try (InputStream in = new FileInputStream(library.file(id, "sav")); OutputStream out = getContentResolver().openOutputStream(u)) { out.write(Library.readAll(in, Library.MAX_FILE)); }
            tell("exported", id);
        } });
    }

    private void receive(final Uri u) {
        tell("copying", "");
        work(new Job() { public void run() throws IOException {
            String name = "Jogo";
            try (Cursor c = getContentResolver().query(u, new String[]{OpenableColumns.DISPLAY_NAME}, null, null, null)) { if (c != null && c.moveToFirst() && c.getString(0) != null) name = c.getString(0); }
            catch (RuntimeException e) { /* the name is optional */ }
            try (InputStream in = getContentResolver().openInputStream(u)) { if (in == null) throw new IOException(); emit("incoming", library.receive(in, name)); }
        } });
    }

    private interface Job { void run() throws IOException; }
    private void work(final Job j) {
        new Thread() { @Override public void run() {
            try { j.run(); } catch (Library.BadFile e) { tell("error", e.getMessage()); } catch (IOException | RuntimeException e) { tell("error", "Não deu para usar este arquivo. Confira o espaço livre e tente de novo."); }
        } }.start();
    }
    private void tell(String type, String text) { emit(type, Library.quote(text)); }
    private void emit(final String type, final String json) {
        runOnUiThread(new Runnable() { public void run() { if (web != null) web.evaluateJavascript("window.fromPhone&&fromPhone('" + type + "'," + json + ")", null); } });
    }

    /** Only content: links, never file: ones, which could point inside this app. */
    private static Uri shared(Intent i) {
        if (i == null) return null;
        Uri u = Intent.ACTION_SEND.equals(i.getAction()) ? (Uri) i.getParcelableExtra(Intent.EXTRA_STREAM) : Intent.ACTION_VIEW.equals(i.getAction()) ? i.getData() : null;
        return u != null && "content".equals(u.getScheme()) ? u : null;
    }
    @Override protected void onNewIntent(Intent i) { super.onNewIntent(i); Uri u = shared(i); if (u != null) { if (ready) receive(u); else waiting = u; } }

    @Override public void onBackPressed() { web.evaluateJavascript("window.fromPhone?(fromPhone('back',''),1):0", new ValueCallback<String>() { public void onReceiveValue(String v) { if (!"1".equals(v)) finish(); } }); }
    // The page saves first and the web view stops only after it.
    @Override protected void onPause() {
        super.onPause();
        web.evaluateJavascript("window.fromPhone&&fromPhone('pause','')", new ValueCallback<String>() { public void onReceiveValue(String v) { if (!isResumedNow && web != null) web.onPause(); } });
        isResumedNow = false;
    }
    private boolean isResumedNow;
    @Override protected void onResume() { super.onResume(); isResumedNow = true; web.onResume(); emit("resume", "\"\""); hideBars(); }
    @Override protected void onSaveInstanceState(Bundle b) { super.onSaveInstanceState(b); b.putString("target", target); }
    @Override protected void onDestroy() { WebView w = web; web = null; ((ViewGroup) w.getParent()).removeView(w); w.destroy(); super.onDestroy(); }
    @Override public void onWindowFocusChanged(boolean focus) { super.onWindowFocusChanged(focus); if (focus) hideBars(); }
    private void hideBars() {
        getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
            | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
    }
}
