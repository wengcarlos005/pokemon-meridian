# Progressão, dificuldade e economia

## Faixas de nível

| Região | Faixa | | Região | Faixa |
|---|---|---|---|---|
| Kanto | 1–100 | | Kalos | 500–600 |
| Hoenn | 100–200 | | Alola | 600–700 |
| Johto | 200–300 | | Galar | 700–850 |
| Sinnoh | 300–400 | | Paldea | 850–1050 |
| Unova | 400–500 | | Pós-jogo | até 1250 |

Hoenn vem antes de Johto porque ela já existe na base; as três primeiras regiões formam o [episódio 1](EPISODIOS.md).

Os dados dos treinadores continuam escritos na escala 1–100; `src/saga_progression.c` converte. Os primeiros níveis de Kanto são iguais aos originais.

## Experiência

- Até o nível 40, curvas oficiais. Depois, o custo de cada nível cresce de forma linear, e não quadrática: subir do 700 ao 701 toma um número de batalhas parecido com o do 100 ao 101.
- Quem está atrás do oponente alcança rápido: acima do nível 100, a diferença conta em dobro.
- Treinadores dão 220% da experiência da fórmula; selvagens, 200%.
- Estar à frente do oponente nunca tira experiência. O desafio vem dos treinadores, que acompanham a equipe; o preço é a equipe passar da faixa de nível da região.
- O time inteiro ganha experiência desde a primeira batalha: metade para quem não lutou. Quem segura o Exp. Share ganha inteira.
- Selvagens aparecem 10% acima do nível escrito na tabela, mais um sorteio que cresce com o nível (0 a 2 no começo, 0 a 6 perto do 50).

Resultado de `balance_sim.py`, **sem contar Pokémon selvagens** nem rejogar batalhas (experiência média por espécie estimada):

| Percurso | Campeão | Equipe ao chegar | Maior desvantagem |
|---|---|---|---|
| Kanto, todos os treinadores | 254 | 274 | 0% |
| Kanto, metade deles | 180 | 190 | 0% |

O simulador falha se for preciso repetir batalhas (mais de 30% abaixo) ou se não houver desafio (mais de 15% acima de um líder, rival ou campeão).

## Oponentes

- Tudo parte de um **grau de 0 a 5** (`src/saga_challenge.c`), que sobe com o nível da jornada e com quem o treinador é: comum, veterano (+1) ou chefe (+2). *Rough* soma 1, *Gentle* tira 1. Antes do nível 20 o grau para em 2, e antes do 16 (Brock), em 1.

| Grau | IA | Treino | Itens segurados |
|---|---|---|---|
| 0 | evita golpes ruins, procura nocaute | IV 5 | — |
| 1 | escolhe bem quem entra | IV 12 | — |
| 2 | supõe os golpes do seu tipo | IV 20, algum EV, golpes escolhidos por cobertura | o ás e 25% dos outros |
| 3 | troca de Pokémon, supõe golpes de status | IV 31, EV, natureza, golpes de TM e um de apoio | 50% |
| 4 | conhece a sua equipe | EV máximo | 85% |
| 5 | conhece os seus golpes e prevê trocas | EV máximo, Full Restore na mochila | todos |

- Chefes ficam à frente da estrada: 3% de nível em Kanto e 1,5% a mais por região, até 16%. Veteranos, metade disso.
- A partir do nível 100 as equipes crescem dentro do tema do treinador: chefes com 4, 5 e depois 6 Pokémon, veteranos com 3 ou 4, comuns com 2 ou 3.
- Golpes escritos para os jogos originais (Tackle no nível 120) são trocados. Nada é sorteado: quem perde encontra a mesma equipe na revanche.
- `tools/saga/teams.py` lê do jogo as equipes prontas de todos os treinadores.
- Líderes, campeões e rivais cobrem 90% da vantagem da sua equipe, sem limite, a partir do nível 16 (o primeiro ginásio fica de fora). Os outros treinadores cobrem metade, no máximo +40%. Ninguém baixa de nível.
- Dificuldade na opção *Challenge* da Bússola, a qualquer momento: *Rough* +5%, *Gentle* −8%.
- A partir da segunda região, Pokémon de treinador que evoluem por nível aparecem evoluídos.
- Os oito líderes de Kanto têm equipes com plano: Brock arma Stealth Rock, Erika e Blaine usam sol, Koga combina veneno com Venoshock, Sabrina usa telas e Trick Room, Giovanni usa areia.
- Elite Four, Campeão e o rival nas fases finais usam a IA mais esperta e trocam de Pokémon.

## Insígnias

1. Liberam movimentos de campo (ordem própria em cada região).
2. Definem até que nível de captura os Pokémon obedecem, na escala da região.
3. Cada uma dá 2% de desconto nas lojas da região (16% com as oito).
4. Permitem que certos lendários abram caminho uma insígnia antes.

## Economia

- Remédios e Poké Balls custam 15% a mais a cada 100 níveis da jornada.
- Lojas que vendem Poké Balls ganham uma prateleira que cresce com as insígnias: Rare Candy (4000 cada), itens X, vitaminas, Full Restore e itens de batalha de 20 a 50 mil.

O dinheiro dos treinadores e a perda por derrota usam a escala 1–100, então os preços valem o mesmo em qualquer região. Usos e fontes novos: desejos de Jirachi, pesquisa de lendários e a Meridian Cup.

## Pós-jogo

A **Meridian Cup**, no navio, abre para o Campeão de Kanto: três batalhas sem descanso. Os rivais acompanham sua equipe e ficam 2% mais fortes a cada título, até 20%.

## Ajustes de ritmo

Ficam em `include/config/saga.h`, `include/config/overworld.h` e, para as duplas selvagens, `include/config/wild_encounter.h`.

| Ajuste | Valor |
|---|---|
| Experiência recebida | +120% (`SAGA_EXP_PERCENT 220`), selvagens +100% (`SAGA_WILD_EXP_PERCENT 200`) |
| Shiny | 1 em 200, também nos iniciais e presentes (`SAGA_SHINY_ROLLS 40`) |
| Batalha em dupla | 1 em 2 treinadores fortes, 1 em 3 comuns |
| Selvagens em dupla | 15% |

`mix.py` trocou os selvagens e as equipes de Kanto e Hoenn; os líderes mantêm o seu Pokémon principal. `mix.py` e `reshape.py` rodam uma vez só: não os aplique de novo sobre os mapas atuais.
