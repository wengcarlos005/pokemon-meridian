# Auditoria visual e de navegação

O que foi verificado, o que estava errado, o que foi corrigido e o que ainda falta.

## Como cada mapa é verificado

| Verificação | Ferramenta | Alcance |
|---|---|---|
| Costuras de tiles, tiles vazios, colisão fora do padrão do original | `tools/saga/audit.py PASTA` (gera uma imagem por mapa) | mapas da saga e de Kanto |
| Passeio no papel: saídas ligadas, portas, pessoas, placas, armadilhas, divisas | `tools/saga/walkaudit.py` | todos os 1.519 mapas |
| Travessia no jogo real, ida e volta, de cada divisa e porta | `tools/saga/crossings.py > lista` e `sweep ROM SYM 4 cross lista` | 729 travessias da saga, 552 de Kanto e Hoenn |
| Scripts, treinadores e placas no jogo real | `sweep ROM SYM 4 all 75-84` | todas as regiões novas |
| O que o jogo desenha contra o que o mapa pede, célula a célula, sem clima | `tools/saga/lookcheck.py` e `sweep ROM SYM 4 shots lista` | todos os mapas externos novos, nenhuma diferença real |
| O que aparece além da beirada | `tools/saga/borders.py` | mapas externos novos |
| Imagem de cada mapa externo vista uma a uma | `tools/saga/audit.py` e capturas do jogo | mapas externos novos |

## Problemas encontrados

| Classe | O que era | Situação |
|---|---|---|
| Jogador preso | Saída de cerca de 160 interiores registrada em altura diferente da do tapete: o jogo ignorava a porta | corrigido |
| Mapa desenhado à mão | Johto, Pallet, Rota 1 e Viridian fugiam do padrão dos originais | refeitos com peças e plantas dos originais |
| Placas sem texto | 57 placas em 42 mapas | corrigido |
| Sombras cortadas | Ginásios de Goldenrod, Olivine, Mahogany e Blackthorn; salas de Will e Bruno | corrigido |
| Costuras de terreno, árvores e penhascos cortados, prédios repetidos ou tapados | oito regiões novas | terreno refeito a partir das rotas e cidades originais |
| Porta tapada | árvore na frente de prédio de enfeite | corrigido |
| Retalho azul atrás das flores | a ponta de uma árvore sobre flores usava um tile provisório como se fosse chão, em 67 mapas | corrigido na origem |
| Beirada que não combina | uma única moldura por mapa: mar virava floresta e montanha virava mar além da borda | o motor continua cada lado com o que há nele (`ContinueEdge`) |
| Geografia | Johto não seguia o mapa real | corrigido |

## O que ainda não está resolvido

- Os ginásios de Johto têm todos a mesma fachada.
- As janelas dos ginásios não acendem à noite.
- Johto e as regiões novas não têm mapa da região: Town Map e Fly não funcionam lá.
- Algumas cavernas e prédios de enfeite só mostram uma mensagem de porta trancada.
- Kanto (fora o começo) e Hoenn usam os mapas originais, sem remodelação.

## Travessias que o teste não completa, de propósito

Guardas de Saffron, tumbas dos Regi, casa do Sr. Briney, Magma Hideout, Sky Pillar, cena do pacote em Viridian, cena do rival em Four Island e as ladeiras de bicicleta: a história ou o terreno do jogo original as fecha.

## Mapas verificados

**SSMeridian** (0 externos, 1 internos)  
Externos:   
Internos: Deck

**Johto** (20 externos, 43 internos)  
Externos: NewBark, Route29, Cherrygrove, Route31, Violet, Route33, Azalea, Route35, Goldenrod, Route37, Ecruteak, Route38, Olivine, Cianwood, Route42, Mahogany, Route44, Blackthorn, Route45, SilverPath  
Internos: NewBark_Lab, NewBark_Center, Cherrygrove_Center, Cherrygrove_Mart, Violet_Center, Violet_Mart, Violet_House, Azalea_Center, Azalea_Mart, Azalea_House, Goldenrod_Center, Goldenrod_House, Goldenrod_Mart, Goldenrod_Tower, Goldenrod_House2, Ecruteak_House, Ecruteak_Center, Ecruteak_Mart, Olivine_Center, Olivine_House, Olivine_Mart, Cianwood_Center, Mahogany_Mart, Mahogany_Center, Blackthorn_Center, Blackthorn_Mart, Blackthorn_House, SilverPath_Center, Violet_Gym, Azalea_Gym, Goldenrod_Gym, Ecruteak_Gym, Cianwood_Gym, Olivine_Gym, Mahogany_Gym, Blackthorn_Gym, Goldenrod_Radio, Ecruteak_Tin, SilverPath_Will, SilverPath_Koga, SilverPath_Bruno, SilverPath_Karen, SilverPath_Lance

**Orange** (11 externos, 24 internos)  
Externos: Valencia, Coral, Mikan, Tangelo, Navel, Mandarin, Trovita, Sunburst, Kumquat, Pinkan, Pomelo  
Internos: Valencia_Lab, Valencia_Casa, Valencia_Center, Valencia_Mart, Mikan_Gym, Mikan_Center, Mikan_Casa, Mikan_Mart, Navel_Gym, Navel_Center, Navel_Casa, Navel_Mart, Trovita_Gym, Trovita_Danca, Trovita_Center, Trovita_Mart, Trovita_Casa, Kumquat_Gym, Kumquat_Hotel, Kumquat_Center, Kumquat_Mart, Pomelo_E1, Pomelo_Center, Pomelo_Mart

**Sinnoh** (22 externos, 53 internos)  
Externos: Sandgem, Rota202, Jubilife, Rota203, Oreburgh, Rota204, Eterna, Rota208, Hearthome, Rota209, Veilstone, Rota214, Pastoria, Rota212, Rota218, Canalave, Rota216, Snowpoint, Rota222, Sunyshore, Rota223, Liga  
Internos: Sandgem_Lab, Sandgem_Center, Sandgem_Mart, Sandgem_Casa, Jubilife_TV, Jubilife_Escola, Jubilife_Center, Jubilife_Casa, Jubilife_Mart, Oreburgh_Museu, Oreburgh_Gym, Oreburgh_Center, Oreburgh_Mart, Oreburgh_Casa, Eterna_Gym, Eterna_Bicicletas, Eterna_Center, Eterna_Casa, Eterna_Mart, Hearthome_Gym, Hearthome_Concurso, Hearthome_Center, Hearthome_Casa, Hearthome_Mart, Veilstone_Loja, Veilstone_Base, Veilstone_Gym, Veilstone_Center, Veilstone_Mart, Pastoria_Gym, Pastoria_Center, Pastoria_Mart, Pastoria_Casa, Canalave_Gym, Canalave_Biblioteca, Canalave_Center, Canalave_Casa, Canalave_Mart, Snowpoint_Templo, Snowpoint_Gym, Snowpoint_Center, Snowpoint_Mart, Sunyshore_Farol, Sunyshore_Gym, Sunyshore_Center, Sunyshore_Mart, Liga_E1, Liga_E2, Liga_E3, Liga_E4, Liga_E5, Liga_Center, Liga_Mart

**Unova** (22 externos, 54 internos)  
Externos: Nuvema, Rota1, Striaton, Rota3, Nacrene, PonteFlecha, Castelia, Rota4, Nimbasa, Rota5, Driftveil, Rota6, Mistralton, Rota7, Icirrus, Rota8, Opelucid, Rota9, Rota11, Undella, Rota10, Liga  
Internos: Nuvema_Lab, Nuvema_Center, Nuvema_Casa, Nuvema_Mart, Striaton_Gym, Striaton_Center, Striaton_Mart, Striaton_Casa, Nacrene_Gym, Nacrene_Center, Nacrene_Cafe, Nacrene_Casa, Nacrene_Mart, Castelia_Base, Castelia_Torre, Castelia_Gym, Castelia_Casa, Castelia_Center, Castelia_Mart, Nimbasa_Estadio, Nimbasa_Gym, Nimbasa_Musical, Nimbasa_Center, Nimbasa_Mart, Driftveil_Mercado, Driftveil_Gym, Driftveil_Center, Driftveil_Mart, Driftveil_Casa, Mistralton_Hangar, Mistralton_Gym, Mistralton_Center, Mistralton_Mart, Mistralton_Casa, Icirrus_Gym, Icirrus_Center, Icirrus_Casa, Icirrus_Mart, Opelucid_Gym, Opelucid_Center, Opelucid_Casa, Opelucid_Casa2, Opelucid_Mart, Undella_Mansao, Undella_Center, Undella_Casa, Undella_Mart, Liga_E1, Liga_E2, Liga_E3, Liga_E4, Liga_E5, Liga_Center, Liga_Mart

**Kalos** (22 externos, 51 internos)  
Externos: Aquacorde, Rota3, Santalune, Rota4, Lumiose, Rota5, Cyllage, Rota11, Shalour, Rota12, Coumarine, Rota13, Laverre, Rota14, Rota16, Anistar, Rota18, Couriway, Rota19, Snowbelle, Rota21, Liga  
Internos: Aquacorde_Lab, Aquacorde_Center, Aquacorde_Mart, Aquacorde_Casa, Santalune_Gym, Santalune_Center, Santalune_Mart, Santalune_Casa, Lumiose_Base, Lumiose_Gym, Lumiose_Cafe, Lumiose_Casa, Lumiose_Center, Lumiose_Mart, Cyllage_Gym, Cyllage_Center, Cyllage_Casa, Cyllage_Mart, Shalour_Gym, Shalour_Torre, Shalour_Center, Shalour_Mart, Coumarine_Porto, Coumarine_Gym, Coumarine_Hotel, Coumarine_Center, Coumarine_Mart, Laverre_Gym, Laverre_Center, Laverre_Casa, Laverre_Atelie, Laverre_Mart, Anistar_Relogio, Anistar_Gym, Anistar_Center, Anistar_Mart, Couriway_Center, Couriway_Estacao, Couriway_Mart, Couriway_Casa, Snowbelle_Gym, Snowbelle_Center, Snowbelle_Casa, Snowbelle_Mart, Liga_E1, Liga_E2, Liga_E3, Liga_E4, Liga_E5, Liga_Center, Liga_Mart

**Alola** (21 externos, 47 internos)  
Externos: Iki, Rota1, Hauoli, Rota2, Heahea, Rota5, Paniola, Rota8, Konikoni, Rota10, Malie, Rota12, Tapu, Rota17, Po, Rota13, Seafolk, Canion, Lanakila, Rota15, Liga  
Internos: Iki_Lab, Iki_Center, Iki_Casa, Iki_Mart, Hauoli_Center, Hauoli_Gym, Hauoli_Mart, Hauoli_Casa, Heahea_Gym, Heahea_Hotel, Heahea_Center, Heahea_Mart, Paniola_Gym, Paniola_Center, Paniola_Rancho, Paniola_Mart, Konikoni_Gym, Konikoni_Center, Konikoni_Farol, Konikoni_Mart, Malie_Gym, Malie_Center, Malie_Biblioteca, Malie_Mart, Tapu_Gym, Tapu_Center, Tapu_Mercado, Tapu_Casa, Po_Base, Po_Center, Po_Casa, Po_Mart, Seafolk_Barco, Seafolk_Gym, Seafolk_Center, Seafolk_Mart, Lanakila_Gym, Lanakila_Center, Lanakila_Abrigo, Lanakila_Mart, Liga_E1, Liga_E2, Liga_E3, Liga_E4, Liga_E5, Liga_Center, Liga_Mart

**Galar** (19 externos, 47 internos)  
Externos: Postwick, Rota1, Motostoke, Rota3, Turffield, Rota5, Hulbury, Selvagem, Hammerlocke, Rota6, Stow, Bosque, Ballonlea, Rota8, Circhester, Rota9, Spikemuth, Rota10, Wyndon  
Internos: Postwick_Lab, Postwick_Center, Postwick_Casa, Postwick_Mart, Motostoke_Oficina, Motostoke_Gym, Motostoke_Hotel, Motostoke_Center, Motostoke_Mart, Turffield_Gym, Turffield_Center, Turffield_Casa, Turffield_Mart, Hulbury_Gym, Hulbury_Center, Hulbury_Farol, Hulbury_Mart, Hammerlocke_Castelo, Hammerlocke_Gym, Hammerlocke_Casa, Hammerlocke_Center, Hammerlocke_Mart, Stow_Gym, Stow_Center, Stow_Feira, Stow_Mart, Ballonlea_Gym, Ballonlea_Center, Ballonlea_Casa, Ballonlea_Mart, Circhester_Gym, Circhester_Hotel, Circhester_Center, Circhester_Casa, Circhester_Mart, Spikemuth_Base, Spikemuth_Gym, Spikemuth_Center, Spikemuth_Casa, Spikemuth_Mart, Wyndon_Torre, Wyndon_E1, Wyndon_E2, Wyndon_E3, Wyndon_E4, Wyndon_Center, Wyndon_Mart

**Paldea** (21 externos, 48 internos)  
Externos: Poco, Sul1, Mesagoza, Sul2, Cortondo, Sul3, Artazon, Leste1, Levincia, Oeste1, Cascarrafa, Oeste2, Porto, Oeste3, Medali, Glaseado, Montenevera, Sul6, Alfornada, Cratera, Liga  
Internos: Poco_Lab, Poco_Center, Poco_Casa, Poco_Mart, Mesagoza_Academia, Mesagoza_Casa, Mesagoza_Gym, Mesagoza_Center, Mesagoza_Mart, Cortondo_Gym, Cortondo_Center, Cortondo_Doceria, Cortondo_Mart, Artazon_Gym, Artazon_Center, Artazon_Casa, Artazon_Mart, Levincia_Radio, Levincia_Gym, Levincia_Center, Levincia_Mart, Cascarrafa_Loja, Cascarrafa_Gym, Cascarrafa_Center, Cascarrafa_Mart, Porto_Leilao, Porto_Center, Porto_Base, Porto_Mart, Medali_Gym, Medali_Restaurante, Medali_Center, Medali_Mart, Montenevera_Gym, Montenevera_Center, Montenevera_Casa, Montenevera_Mart, Alfornada_Gym, Alfornada_Center, Alfornada_Forno, Alfornada_Mart, Liga_E1, Liga_E2, Liga_E3, Liga_E4, Liga_E5, Liga_Center, Liga_Mart

**Hisui** (17 externos, 41 internos)  
Externos: Jubileu, Campos1, Coracao, Campos2, Grande, Charco1, Solaceon, Charco2, Lago, Coronet1, Celestica, Costa1, Ginkgo, Gelo1, Neve, Coronet2, Templo  
Internos: Jubileu_Lab, Jubileu_Gym, Jubileu_Center, Jubileu_Casa, Jubileu_Mart, Coracao_Center, Coracao_Gym, Coracao_Casa, Coracao_Mart, Grande_Gym, Grande_Center, Grande_Mart, Grande_Casa, Solaceon_Center, Solaceon_Gym, Solaceon_Casa, Solaceon_Mart, Lago_Center, Lago_Gym, Lago_Mart, Lago_Casa, Celestica_Base, Celestica_Gym, Celestica_Center, Celestica_Mart, Celestica_Casa, Ginkgo_Barco, Ginkgo_Center, Ginkgo_Gym, Ginkgo_Mart, Neve_Gym, Neve_Center, Neve_Casa, Neve_Mart, Templo_E1, Templo_E2, Templo_E3, Templo_E4, Templo_E5, Templo_Center, Templo_Mart
