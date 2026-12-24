# Página do console

`index.html` precisa de `mgba.js` e `mgba.wasm` ao lado: é o mGBA (MPL-2.0) sem threads, que roda sem os cabeçalhos de isolamento. Os dois vêm do pacote npm `pi-extension-gba` 0.1.3, pasta `vendor/mgba-wasm/dist/`:

```bash
npm pack pi-extension-gba@0.1.3
```

Nunca coloque o `.gba` junto dos arquivos publicados.
