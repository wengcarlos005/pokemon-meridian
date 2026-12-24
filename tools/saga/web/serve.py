#!/usr/bin/env python3
"""Plays a local ROM in the browser: serve.py ROM [PORT]

The emulator is mGBA compiled to WebAssembly (MPL-2.0, github.com/thenick775/mgba),
downloaded once from npm. The ROM never leaves this machine except to the browser of
whoever can reach the port, so keep the port private. The save is ROM_NAME.sav, next to it.
"""
import hashlib, http.server, io, os, sys, tarfile, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
CORE = os.path.join(HERE, "core")
VERSION = "2.7.1"
URL = f"https://registry.npmjs.org/@thenick775/mgba-wasm/-/mgba-wasm-{VERSION}.tgz"
SHA512 = "cad602028110b926dbb1513e95b837356fbe89888b3ea68e539021d9abbfcca32944100b3360d50cca84f0beeb4f98576b9ca2b99a49ace28d464ffea4497297"
CORE_FILES = ("mgba.js", "mgba.wasm", "mgba.data", "mgba.wrapper.js")
MAX_SAVE = 1 << 18
TYPES = {".html": "text/html; charset=utf-8", ".js": "text/javascript", ".wasm": "application/wasm"}


def fetch_core():
    if all(os.path.exists(os.path.join(CORE, f)) for f in CORE_FILES):
        return
    data = urllib.request.urlopen(URL, timeout=60).read()
    if hashlib.sha512(data).hexdigest() != SHA512:
        sys.exit("O emulador baixado nao confere com o esperado.")
    os.makedirs(CORE, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data)) as tar:
        for name in CORE_FILES:
            with open(os.path.join(CORE, name), "wb") as out:
                out.write(tar.extractfile("package/dist/" + name).read())


class Handler(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def reply(self, status, body=b"", kind="application/octet-stream"):
        self.send_response(status)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-cache")
        # mGBA uses threads, which browsers only allow on isolated pages.
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.end_headers()
        if self.command != "HEAD":
            self.wfile.write(body)

    def do_GET(self):
        path = self.path.split("?")[0].lstrip("/") or "index.html"
        if path == "rom":
            target = ROM
        elif path == "save":
            target = SAVE
        elif path == "index.html":
            target = os.path.join(HERE, path)
        elif path in CORE_FILES:
            target = os.path.join(CORE, path)
        else:
            return self.reply(404)
        if not os.path.exists(target):
            return self.reply(204 if path == "save" else 404)
        with open(target, "rb") as f:
            self.reply(200, f.read(), TYPES.get(os.path.splitext(path)[1], "application/octet-stream"))

    do_HEAD = do_GET

    def do_POST(self):
        size = int(self.headers.get("Content-Length") or 0)
        # A custom header cannot be sent by another site, so only our page writes saves.
        if self.path != "/save" or self.headers.get("X-Meridian") != "1" or not 0 < size <= MAX_SAVE:
            self.close_connection = True
            return self.reply(400)
        data = self.rfile.read(size)
        if os.path.exists(SAVE):
            os.replace(SAVE, SAVE + ".bak")
        with open(SAVE + ".tmp", "wb") as f:
            f.write(data)
        os.replace(SAVE + ".tmp", SAVE)
        self.reply(204)

    def log_message(self, *args):
        pass


if __name__ == "__main__":
    if len(sys.argv) < 2 or not os.path.exists(sys.argv[1]):
        sys.exit(__doc__)
    ROM = os.path.abspath(sys.argv[1])
    SAVE = os.path.splitext(ROM)[0] + ".sav"
    PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 8000
    fetch_core()
    print(f"Pronto: http://localhost:{PORT}  (no Codespaces: aba PORTS, porta {PORT}, icone de globo)", flush=True)
    http.server.ThreadingHTTPServer(("127.0.0.1", PORT), Handler).serve_forever()
