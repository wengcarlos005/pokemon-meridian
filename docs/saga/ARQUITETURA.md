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

### Espaço para as nove regiões (mudança profunda)

1. **Episódios com transferência de save (recomendado).** Um cartucho por grupo de regiões, com a mesma engine. O save leva equipe, caixas, dinheiro, lendários e escolhas. Funciona em qualquer emulador e em hardware.
2. **Enxugar a ROM.** Os maiores blocos são sprites, animações, gritos e músicas. Retirar o que uma região não usa libera alguns MB: provavelmente uma região a mais, não sete.
3. **Mapper (cartucho acima de 32 MB).** Exige trocar bancos na engine, e quase nenhum emulador comum o suporta.

## Onde fica cada sistema

| Sistema | Código | Dados |
|---|---|---|
| Faixas de nível, escala de oponentes | `src/saga_progression.c` | tabela no topo do arquivo |
| Curvas de experiência | `src/data/pokemon/experience_tables.h` (gerado) | `tools/saga/gen_exp_tables.py` |
| Influência dos lendários | `src/saga_influence.c`, `data/scripts/saga_influence.inc` | `src/data/saga/influences.psv`, `influence_events.h` |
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
| Ver um mapa em texto | `python3 tools/saga/mapinfo.py Route3_Frlg` |

A suíte completa (`make check`) leva cerca de 15 minutos. Cinco testes estão marcados como falha conhecida: comparam o save e o Pokémon com o formato original, que mudou de propósito. Por isso **saves de outras ROMs não são compatíveis**.

`data/scripts/saga_test.inc` contém atalhos para o teste por roteiro. Eles somem em `make release`.

Não distribua a ROM compilada nem a envie ao repositório (`.gitignore` já a exclui).
