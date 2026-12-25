# Johto e o gerador de mapas

Terceira região do episódio 1, níveis 200–300. O Capitão do S.S. Meridian leva até New Bark depois do título de Hoenn.

- 20 mapas externos, 8 ginásios com treinadores, Torre de Rádio, Torre do Sino e a Liga (Will, Koga, Bruno, Karen, Lance).
- Ordem das insígnias: Falkner, Bugsy, Whitney, Morty, Chuck, Jasmine, Pryce, Clair. Trabalhadores fecham as saídas até a insígnia certa.
- Elm entrega um inicial de Johto. Cada líder dá uma mega pedra.
- Celebi, Raikou, Entei, Suicune, Lugia e Ho-Oh esperam nos mapas; pedem 4 ou 8 insígnias.
- O balseiro liga Olivine e Cianwood.

## Como mudar

| Arquivo | O que tem |
|---|---|
| `tools/saga/art/johto_data.py` | mapas, textos, equipes, encontros |
| `tools/saga/art/kanto_data.py` | cidades de Kanto redesenhadas (hoje, Viridian) |
| `tools/saga/art/pallet.py` | Pallet Town e Rota 1 |
| `tools/saga/art/original.py` | prédios, montanhas e portas, recortados dos mapas originais de FireRed e Emerald da base |
| `tools/saga/art/halls.py` | ginásios, torres e Liga, montados com salas originais |

Rode `python3 tools/saga/art/johto.py [pasta das prévias]` e depois `make`. O gerador percorre cada mapa a pé e só grava se todas as saídas, portas, pessoas e itens forem alcançáveis.
Não edite à mão os arquivos `Johto_*`, `data/scripts/johto.inc` nem os trechos entre `Johto begin` e `Johto end`.

Toda a arte dos mapas vem da própria base, sem cor nem desenho alterado; só a disposição é nossa. De dia as cores são as originais; manhã, entardecer e noite tingem a tela (`OW_ENABLE_DNS`), e as janelas acendem à noite (arquivos `.pla`, gerados por `tools/saga/art/texture.py`).

Depois de rodar `tools/saga/art/johto.py`, rode sempre `tools/saga/pt.py` e `tools/saga/art/texture.py`, nessa ordem.

Cada conjunto de peças comporta cinco paletas de prédios: `SETS`, em `johto.py`, diz qual conjunto cada cidade usa.

Um mapa visto a partir do vizinho é desenhado com o conjunto de peças do vizinho. Por isso o que fica junto a uma saída para um mapa antigo é copiado para o conjunto comum (`share()`), e nenhum prédio pode ficar ali.

## Limites atuais

- Sem mapa da região: Town Map, Fly e Teleport não funcionam em Johto.
- Os líderes que não existem na base usam retratos parecidos de outros treinadores.
- Centros, lojas e casas usam os interiores de Kanto.
