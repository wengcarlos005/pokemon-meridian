# Arquitetura

Base: [`pokeemerald-expansion` 1.18.0](https://github.com/rh-hideout/pokeemerald-expansion), decompilação pública. Uma única ROM contém Kanto e Hoenn; a engine roda no modo FireRed com a definição `SAGA`.

## Limites do cartucho e como o projeto lida com eles

| Recurso | Limite | Hoje | Consequência |
|---|---|---|---|
| ROM | 32 MB | 29,4 MB (87,6%) | **As nove regiões não cabem em um cartucho comum** |
| EWRAM / IWRAM | 256 KB / 32 KB | ~86% cada | Tabelas novas ficam na ROM (`const`) |
| Save (SaveBlock3) | 1.624 B | menos de 100 B usados pela saga | Folga para as próximas regiões |
| Nível | 7 bits na engine original | 16 bits na memória; 1.250 máximo | Alterado: experiência em 30 bits, dano em 64 bits |
| Flags e vars | uma lista por jogo | um banco por região | Kanto `0x000`, Hoenn `0x900`, saga depois |
| Dados de treinador | até 855 por jogo | faixas por região | Kanto 0–767, Hoenn 768–1631, saga 1632+ |

### Espaço para as nove regiões

**Decidido: episódios com transferência de save.** Ver [`EPISODIOS.md`](EPISODIOS.md). Foram descartados enxugar a ROM (renderia cerca de uma região) e um cartucho com mapper (quase nenhum emulador roda).

## Onde fica cada sistema

| Sistema | Código | Dados |
|---|---|---|
| Faixas de nível, escala de oponentes | `src/saga_progression.c` | tabela no topo do arquivo |
| Curvas de experiência | `src/data/pokemon/experience_tables.h` (gerado) | `tools/saga/gen_exp_tables.py` |
| Influência dos lendários | `src/saga_influence.c`, `data/scripts/saga_influence.inc` | `src/data/saga/influences.psv`, `influence_events.h` |
| Episódios e passagem do save | `src/saga_episode.c` | `include/config/saga.h` |
| História | `data/scripts/saga_story.inc` | capítulo em `VAR_SAGA_CHAPTER` |
| Navio (centro entre regiões) | `data/maps/SSMeridian_Deck/` | mapa próprio |
| Treinadores da saga | — | `src/data/trainers_saga.party` |
| Flags e vars da saga | — | `include/constants/saga_*.h` |

Funções da engine consultam a influência por ganchos pequenos (`SagaInfluence_*`). Nenhum mapa precisa saber que lendários existem.

## Como acrescentar

**Uma passiva.** Mude `PLAN` para `ON` em `influences.psv`, rode `python3 tools/saga/gen_influences.py` e use `IsInfluenceActive(INFLUENCE_X)` no ponto da engine. Se for um poder ativado, acrescente uma linha em `sPowers` e o script.

**Um evento.** Acrescente uma linha **no fim** de `sResonances` (o índice é salvo): mapa, lendários exigidos, espécie, nível e texto. A Bússola, as dicas da Linden e o save passam a reconhecê-lo sozinhos.

**Uma região.** Preencha a linha dela em `sRegionProfiles`, crie o banco de flags/vars e o grupo de mapas e acrescente o destino ao capitão em `SSMeridian_Deck/scripts.inc`.

## Compilar, editar e testar

```bash
make -j4
```

Gera `pokesaga.gba`. Dependências em `docs/INSTALL.md`. Mapas abrem no [Porymap](https://github.com/huderlem/porymap); scripts em `.inc` ou `.pory` ([Poryscript](https://github.com/huderlem/poryscript)).

| Verificação | Comando |
|---|---|
| Testes da saga dentro da engine | `make check TESTS="Saga"` |
| Simulação de equilíbrio | `python3 tools/saga/balance_sim.py` |
| Tabela de lendários em dia | `python3 tools/saga/gen_influences.py --check` |
| Curvas em dia | `python3 tools/saga/gen_exp_tables.py --check` |
| Jogar por roteiro, sem tela | `tools/saga/run.sh PASTA < roteiro` |
| Ler todos os ramos dos scripts (variável, flag ou personagem que não existe) | `python3 tools/saga/check_scripts.py` |
| Rodar os scripts de todos os mapas no emulador | `gcc -O2 -o sweep tools/saga/sweep.c -lmgba` e `arm-none-eabi-nm pokesaga.elf > sym.txt`, depois `./sweep pokesaga.gba sym.txt 4` |
| Ver um mapa em texto | `python3 tools/saga/mapinfo.py Route3_Frlg` |

A suíte completa (`make check`) leva cerca de 15 minutos. Cinco testes estão marcados como falha conhecida: comparam o save e o Pokémon com o formato original, que mudou de propósito. Por isso **saves de outras ROMs não são compatíveis**.

No relatório da varredura, `CRASH` é erro. `STUCK` é um script que não terminou no tempo dado: pode ser só uma cena longa ou um menu (aumente com `SWEEP_MAX=9000`). `MISSING` e `ABSENT` são personagens fora de cena naquele momento da história.

As falhas recuperáveis da engine (`assertf`) não param o jogo do jogador: vão para o log do emulador. A tela azul só aparece com `gSagaStopOnAssert` ligado, como a varredura faz.

`data/scripts/saga_test.inc` contém atalhos para o teste por roteiro. Eles somem em `make release`.

Não distribua a ROM compilada nem a envie ao repositório (`.gitignore` já a exclui).

## Relógio, clima e recompensas

- Um dia do jogo dura 72 minutos. O relógio (`src/fake_rtc.c`) fica em `SagaEpisodeSave.clock`, em bytes que antes eram reserva: saves antigos continuam válidos e começam às 10h.
- O clima ao ar livre muda a cada três horas do jogo (`GetSagaMapWeather`, em `src/saga_progression.c`), só em mapas com `WEATHER_SUNNY`.
- Marcos de captura e de batalhas entregam prêmios enquanto o jogador anda (`SagaProgression_TryReward`). Os contadores são `VAR_SAGA_CATCH_REWARDS` e `VAR_SAGA_BATTLE_REWARDS`.
- Golpes Z, Dynamax/Gigantamax e Terastal são liberados no convés do S.S. Meridian, com 4, 5 e 6 insígnias de Kanto. Ligar o Dynamax também o libera para os treinadores.

## Menus e grandes poderes

- `src/saga_map.c`: tela START > MAPA, uma página por região (L e R trocam). Desenhos e tabela de lugares: `tools/saga/art/regionmap.py`, que confere cada estrada com as conexões reais dos mapas. Ao criar um lugar ao ar livre numa região nova, coloque-o em `REGIONS` nesse arquivo e rode-o de novo; ele para com erro se faltar algum.
  - A mesma tela serve ao Voar (`SagaMap_OpenFly`). Cidade visitada: em Kanto e Hoenn, as flags originais; nas outras, um bit em `VAR_SAGA_VISITED_FIRST + região`, na ordem de `towns` em `REGIONS`. Os saves usam essa ordem: só acrescente cidades no fim. Para outra região, o grupo também precisa ter um Pokémon no nível mínimo dela.
- `src/saga_menu.c`: textura que desliza atrás dos menus (BG3) e trama das janelas. Arte: `tools/saga/art/menus.py`.
- `src/saga_anim.c`: emblemas, cápsula, golpe crítico e entrada do treinador. Os roteiros ficam em `data/battle_anim_scripts.s` (`gBattleAnimGeneral_MegaEvolution`, `_DynamaxGrowth`, `_ZMoveActivate`, `_SagaCritical`). Arte: `tools/saga/art/emblems.py`.
- `SAGA_TRAINER_CALL` (`include/config/saga.h`) liga a entrada do treinador.
- Para ver uma animação: roteiros `Saga_Test_Show…` com `tools/saga/play.c` (`rec` grava os quadros).

## Texto em português

A tradução fica em `tools/saga/pt/*.txt`, uma linha por texto, e `tools/saga/pt.py` a aplica com as quebras de linha certas. `pt.py status` mostra o que falta e `pt.py dump PADRÃO` lista os textos em inglês.

| Arquivo em `tools/saga/pt/` | O que traduz |
|---|---|
| `*.txt` | textos com rótulo (`Rótulo: texto`), scripts, mapas, golpes, itens e habilidades |
| `c.pairs` | textos soltos no código C: `@ arquivo` e depois `inglês => português` |
| `dex.pairs` | categorias e descrições da Pokédex |

Os pares são achados pelo texto em inglês. Para mudar uma tradução já aplicada, edite o par, desfaça o arquivo C com `git checkout` da versão em inglês e rode `pt.py` de novo. Nomes de itens, golpes, habilidades, lugares e naturezas ficam em inglês de propósito.
