# Jogar

## Na página do console (sem Codespace)

A página <https://claude.ai/artifact/MxGnJ4o5kxBJP8ipj3aRkp> é só o emulador. Escolha o `pokesaga.gba` na primeira vez; ele e o save ficam guardados no navegador. Para outras pessoas abrirem, o dono precisa compartilhar a página pelo menu dela.

A página não inclui o jogo, e o `.gba` não deve ser publicado: cada pessoa gera a própria cópia por um dos caminhos abaixo. No Codespace, use **Baixar jogo**.

O código está em `tools/saga/web/artifact/`. Para relatar um problema do teste, abra uma [issue](https://github.com/wengcarlos005/pokemon-meridian/issues/new?template=teste.yml).

## No navegador, sem instalar nada (GitHub Codespaces)

1. Entre no GitHub com a sua conta e abra <https://codespaces.new/wengcarlos005/pokemon-meridian>.
2. Clique em **Create codespace** e espere. Na primeira vez, preparar o ambiente e compilar leva alguns minutos.
3. Quando aparecer **Pronto**, o jogo abre em outra aba. Se não abrir, vá na aba **PORTS**, linha **Jogar**, e clique no ícone de globo.

Para voltar depois, abra <https://github.com/codespaces> e escolha o mesmo Codespace.

- **Mantenha a porta como Private.** Como Public, qualquer pessoa com o link abriria o jogo.
- Salve pelo menu do jogo (Start, SAVE) e espere aparecer "Save guardado". O arquivo fica no Codespace, em `pokesaga.sav`.
- Codespaces parados por muito tempo são apagados pelo GitHub, com o save junto. Use **Baixar save** de vez em quando; **Enviar save** traz o arquivo de volta.
- O uso gratuito tem um limite mensal de horas. Pare o Codespace quando terminar de jogar.

| Teclado | Botão |
|---|---|
| Setas | direcional |
| X / Z | A / B |
| Enter / Backspace | Start / Select |
| A / S | L / R |

No celular aparecem botões na tela. Na tela de título, Select começa um jogo novo sem a introdução (atalho de desenvolvimento).

## No computador

Compile como em [`INSTALL.md`](../../INSTALL.md) e abra `pokesaga.gba` no [mGBA](https://mgba.io), ou rode `tools/saga/web/play.sh` e abra `http://localhost:8000`.

O emulador da página é o [mGBA em WebAssembly](https://github.com/thenick775/mgba) (MPL-2.0), baixado do npm na primeira execução.
