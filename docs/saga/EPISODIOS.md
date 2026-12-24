# Episódios

As nove regiões não cabem em 32 MB. A saga é dividida em cartuchos com a mesma engine, e o save passa de um para o outro.

| Episódio | Regiões | Níveis | Estado |
|---|---|---|---|
| 1 | Kanto, Hoenn, Johto | 1–300 | jogável |
| 2 | Sinnoh, Unova | 300–500 | cartucho compila e recebe o save; mapas por fazer |
| 3 | Kalos, Alola | 500–700 | planejado |
| 4 | Galar, Paldea | 700–1050 | planejado |

Hoenn vem antes de Johto porque já existe na base. Johto foi desenhada do zero e é compacta ([JOHTO.md](JOHTO.md)).

## Para o jogador

1. Seja Campeão de todas as regiões do episódio e salve.
2. Faça uma **cópia** do arquivo de save (`.sav`) com o nome da ROM do episódio seguinte: de `pokesaga.sav` para `pokesaga2.sav`.
3. Abra o novo episódio e escolha **CONTINUE**. A aventura recomeça no S.S. Meridian.

O arquivo do episódio anterior não é alterado: dá para voltar a ele quando quiser. O que for feito depois da cópia não passa para o episódio seguinte. Use o save do próprio jogo, não o save state do emulador.

| Vai junto | Fica para trás |
|---|---|
| Equipe, caixas e Pokémon do Day Care | Cidades, rotas e portos anteriores |
| Bolsa, itens do PC, dinheiro, fichas | Treinadores vencidos e eventos dos mapas |
| Pokédex, tempo de jogo, opções | Bases secretas e pés de berry |
| Influência dos lendários, eventos e recompensas | Lendário errante que não foi capturado |
| Capítulo, escolhas e recorde da Meridian Cup | |
| Registro de insígnias e títulos por região | |

Com todas as caixas cheias, o Pokémon do Day Care permanece guardado no save, sem se perder.

## O que o menu inicial faz com cada arquivo

| Arquivo | Resultado |
|---|---|
| Do próprio episódio | continua normalmente |
| Do episódio anterior, terminado | avisa e converte ao escolher CONTINUE |
| De um episódio anterior, não terminado | recusa e volta ao título |
| De um episódio mais novo | recusa e volta ao título |

Ao recusar, o jogo não abre o menu, para que NEW GAME não apague o arquivo. A conversão acontece na memória: nada é gravado até o jogador salvar.

## Como funciona

- `src/saga_episode.c` faz tudo. `struct SagaEpisodeSave`, no fim do SaveBlock3, guarda o episódio, as insígnias e os títulos. É atualizada em todo save.
- Os bancos de flags e vars das regiões são **reciclados**: a primeira região de cada episódio usa o de Kanto e a segunda, o de Hoenn. Por isso, um episódio só pode consultar o passado por `SagaEpisode_WasChampionOf` e `badges[]`, ou pelas flags e vars `SAGA_*`.
- **Uma escolha que precise valer nos próximos episódios deve usar uma flag ou var da saga**, nunca uma de região.
- `make EPISODE=2` gera `pokesaga2.gba`. Nos scripts, use `#if SAGA_EPISODE == 2`.

### Regras de compatibilidade

- Espécies, itens, golpes, flags `SAGA_*` e eventos de lendários: só acrescentar no fim, nunca reordenar.
- O tamanho do save está fixado em `include/config/saga.h`. Se mudar, a compilação para com um erro. Nesse caso, desfaça ou aumente `SAGA_SAVE_FORMAT` e escreva a conversão.

### Nova versão do mesmo episódio

O jogador troca o arquivo `.gba`, mantém o `.sav` com o mesmo nome da ROM e escolhe **CONTINUE**.

- Mapas novos entram no fim de `gMapGroup_Johto` ou num grupo novo. Nunca remover nem reordenar: o save guarda o número do mapa.
- Se uma versão mudar a **forma** de um mapa, aumente `SAGA_MAP_REVISION` em `include/config/saga.h`. Um save de revisão anterior abre no último ponto de cura, e não dentro de uma parede.
- `tools/saga/art/johto.py` guarda os números já usados de flags e treinadores e só acrescenta no fim.

## Falta para o episódio 2

- Mapas de Sinnoh e Unova, e a ligação das duas regiões aos bancos (`GetCurrentRegion`, `ResolveRegionFlag`).
- Retirar da ROM os mapas de Kanto e Hoenn. Hoje eles ainda são compilados, mas não há caminho até eles.
- Definir como começa quem não tem save do episódio 1. NEW GAME ainda abre Pallet Town.
