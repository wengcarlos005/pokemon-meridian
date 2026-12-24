# Episódios

As nove regiões não cabem em 32 MB. A saga é dividida em cartuchos com a mesma engine, e o save passa de um para o outro.

| Episódio | Regiões | Níveis | Estado |
|---|---|---|---|
| 1 | Kanto, Hoenn | 1–200 | jogável |
| 2 | Johto, Sinnoh | 200–400 | cartucho compila e recebe o save; mapas por fazer |
| 3 | Unova, Kalos | 400–600 | planejado |
| 4 | Alola, Galar, Paldea | 600–1050 | planejado; pode precisar ser dividido em dois |

Hoenn vem antes de Johto porque já existe na base.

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

## Falta para o episódio 2

- Mapas de Johto e Sinnoh, e a ligação das duas regiões aos bancos (`GetCurrentRegion`, `ResolveRegionFlag`).
- Retirar da ROM os mapas de Kanto e Hoenn. Hoje eles ainda são compilados, mas não há caminho até eles.
- Definir como começa quem não tem save do episódio 1. NEW GAME ainda abre Pallet Town.
