# Meridian GBA para Android

Emulador para celular (Android 8 ou mais novo). A janela nativa cuida dos arquivos; `assets/` desenha os controles e roda o mGBA (MPL-2.0) em WebAssembly. Nenhum jogo vai dentro do APK.

```bash
tools/saga/android/build.sh ~/meridian.keystore /tmp/apk
```

- A chave assina o app. Sem ela não dá para atualizar um app já instalado. Nunca a coloque no repositório.
- Aumente `versionCode` em `AndroidManifest.xml` a cada versão.
- `test/LibraryTest.java` testa a biblioteca de jogos sem Android; o comando está no próprio arquivo.
