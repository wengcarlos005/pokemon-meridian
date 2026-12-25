BattleFrontier_Lounge2_MapScripts::
	.byte 0

@ This NPC gives hints about a random facility or battle mode.
@ For battle modes he gives generic advice
@ For facilities, depending on how far the player has progressed he will say either
@    The name of the Frontier Brain there
@    The type and description of the 3 pokemon they use in their silver battle
@    The type and description of the 3 pokemon they use in their gold battle
BattleFrontier_Lounge2_EventScript_FrontierManiac::
	lock
	faceplayer
	goto_if_set FLAG_MET_BATTLE_FRONTIER_MANIAC, BattleFrontier_Lounge2_EventScript_AlreadyMetManiac
	setflag FLAG_MET_BATTLE_FRONTIER_MANIAC
	msgbox BattleFrontier_Lounge2_Text_FrontierManiacIntro, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge2_EventScript_GiveAdvice
	end

BattleFrontier_Lounge2_EventScript_AlreadyMetManiac::
	msgbox BattleFrontier_Lounge2_Text_SwingByForTheLatestWord, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge2_EventScript_GiveAdvice
	end

BattleFrontier_Lounge2_EventScript_GiveAdvice::
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_SINGLES, BattleFrontier_Lounge2_EventScript_BufferSingle
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_DOUBLES, BattleFrontier_Lounge2_EventScript_BufferDouble
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_MULTIS, BattleFrontier_Lounge2_EventScript_BufferMulti
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_LINK, BattleFrontier_Lounge2_EventScript_BufferMultiLink
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_DOME, BattleFrontier_Lounge2_EventScript_BufferBattleDome
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_FACTORY, BattleFrontier_Lounge2_EventScript_BufferBattleFactory
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PALACE, BattleFrontier_Lounge2_EventScript_BufferBattlePalace
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_ARENA, BattleFrontier_Lounge2_EventScript_BufferBattleArena
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PIKE, BattleFrontier_Lounge2_EventScript_BufferBattlePike
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PYRAMID, BattleFrontier_Lounge2_EventScript_BufferBattlePyramid
@ <= FRONTIER_MANIAC_TOWER_LINK is any Battle Tower mode
	call_if_le VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_LINK, BattleFrontier_Lounge2_EventScript_BattleTowerNews
@ >= FRONTIER_MANIAC_DOME is any facility other than Battle Tower
	call_if_ge VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_DOME, BattleFrontier_Lounge2_EventScript_FacilityNews
	special ShowFrontierManiacMessage
	waitmessage
	waitbuttonpress
	release
	end

BattleFrontier_Lounge2_EventScript_BattleTowerNews::
	msgbox BattleFrontier_Lounge2_Text_BattleTowerIsHottest, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge2_EventScript_FacilityNews::
	msgbox BattleFrontier_Lounge2_Text_FacilityIsHottest, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge2_EventScript_BufferSingle::
	bufferstdstring STR_VAR_1, STDSTRING_SINGLE
	return

BattleFrontier_Lounge2_EventScript_BufferDouble::
	bufferstdstring STR_VAR_1, STDSTRING_DOUBLE
	return

BattleFrontier_Lounge2_EventScript_BufferMulti::
	bufferstdstring STR_VAR_1, STDSTRING_MULTI
	return

BattleFrontier_Lounge2_EventScript_BufferMultiLink::
	bufferstdstring STR_VAR_1, STDSTRING_MULTI_LINK
	return

BattleFrontier_Lounge2_EventScript_BufferBattleDome::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_DOME
	return

BattleFrontier_Lounge2_EventScript_BufferBattleFactory::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_FACTORY
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePalace::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PALACE
	return

BattleFrontier_Lounge2_EventScript_BufferBattleArena::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_ARENA
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePike::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PIKE
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePyramid::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PYRAMID
	return

BattleFrontier_Lounge2_EventScript_Maniac1::
	lock
	msgbox BattleFrontier_Lounge2_Text_NewsGatheringPower, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_Maniac2::
	lock
	msgbox BattleFrontier_Lounge2_Text_AmazingPowersOfObservation, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_Maniac3::
	lock
	msgbox BattleFrontier_Lounge2_Text_AmazingPowerOfPersuasion, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_TriathleteF::
	msgbox BattleFrontier_Lounge2_Text_ThisPlaceIsScaringMe, MSGBOX_NPC
	end

BattleFrontier_Lounge2_Text_FrontierManiacIntro::
	.string "Olá! Em matéria de notícias da FRENTE\n"
	.string "DE BATALHA, sou o n.o 1.\p"
	.string "Pode me considerar o MANÍACO DA\n"
	.string "FRENTE.\p"
	.string "Só para confirmar: você é TREINADOR,\n"
	.string "não é?\p"
	.string "Terei prazer em contar as notícias mais\n"
	.string "quentes que juntei sobre a FRENTE DE\l"
	.string "BATALHA.$"

BattleFrontier_Lounge2_Text_SwingByForTheLatestWord::
	.string "Olá! Passou para me interrogar sobre as\n"
	.string "últimas? Oh, tudo bem!$"

@ Unused
BattleFrontier_Lounge2_Text_MyInformationsBeenUsefulRight::
	.string "E então? E então? E então?\p"
	.string "Com certeza minhas informações foram\n"
	.string "muito úteis, né?$"

BattleFrontier_Lounge2_Text_FacilityIsHottest::
	.string "Vejamos…\p"
	.string "Parece que o lugar mais quente do\n"
	.string "momento é: {STR_VAR_1}.$"

BattleFrontier_Lounge2_Text_BattleTowerIsHottest::
	.string "Vejamos…\p"
	.string "Na TORRE DE BATALHA, o mais quente do\n"
	.string "momento é: {STR_VAR_1}.$"

BattleFrontier_Lounge2_Text_SalonMaidenIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é uma TREINADORA\n"
	.string "misteriosa chamada DAMA DO SALÃO.$"

BattleFrontier_Lounge2_Text_SalonMaidenSilverMons::
	.string "Já enfrentou a DAMA DO SALÃO?\p"
	.string "Quando avalia o oponente, parece que\n"
	.string "ela usa estes POKéMON:\p"
	.string "Um POKéMON PSI do tipo PSÍQUICO, um\n"
	.string "POKéMON VULCÃO do tipo FOGO e um\l"
	.string "POKéMON DORMINHOCO do tipo NORMAL.$"

BattleFrontier_Lounge2_Text_SalonMaidenGoldMons::
	.string "Já enfrentou a DAMA DO SALÃO quando\n"
	.string "ela está séria?\p"
	.string "Quando batalha com tudo, parece que ela\n"
	.string "usa estes POKéMON:\p"
	.string "Um POKéMON ÉON DRAGÃO e PSÍQUICO, um\n"
	.string "POKéMON TROVÃO do tipo ELÉTRICO e um\l"
	.string "POKéMON DORMINHOCO do tipo NORMAL.$"

BattleFrontier_Lounge2_Text_DomeAceIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é um TREINADOR\n"
	.string "extravagante chamado ÁS DO DOMO.$"

BattleFrontier_Lounge2_Text_DomeAceSilverMons::
	.string "Já enfrentou o ÁS DO DOMO?\p"
	.string "Quando não leva o oponente a sério, ele\n"
	.string "usa estes três POKéMON:\p"
	.string "Um POKéMON DRAGÃO dos tipos DRAGÃO e\n"
	.string "VOADOR, um POKéMON PEIXE-LAMA de ÁGUA\l"
	.string "e TERRA e um POKéMON CHAMA de FOGO e\l"
	.string "VOADOR.$"

BattleFrontier_Lounge2_Text_DomeAceGoldMons::
	.string "Já enfrentou o ÁS DO DOMO quando ele\n"
	.string "está sério?\p"
	.string "Quando mostra sua estratégia, ele usa\n"
	.string "estes três POKéMON:\p"
	.string "Um POKéMON ÉON de DRAGÃO e VOADOR, um\n"
	.string "POKéMON PEIXE-LAMA de ÁGUA e TERRA e\l"
	.string "um POKéMON PERNA DE FERRO de AÇO e\l"
	.string "PSÍQUICO.$"

BattleFrontier_Lounge2_Text_FactoryHeadIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é um TREINADOR\n"
	.string "excêntrico chamado CHEFE DA FÁBRICA.$"

BattleFrontier_Lounge2_Text_FactoryHeadSilverMons::
	.string "Já enfrentou o CHEFE DA FÁBRICA?\p"
	.string "Deixe-me ver… Quando vai batalhar, ele\n"
	.string "só pega três POKéMON alugados.\p"
	.string "Batalha quase nas mesmas condições\n"
	.string "que você.$"

BattleFrontier_Lounge2_Text_FactoryHeadGoldMons::
	.string "Já enfrentou o CHEFE DA FÁBRICA\n"
	.string "quando ele está sério?\p"
	.string "Mesmo quando vai com tudo, ele pega\n"
	.string "três POKéMON alugados.\p"
	.string "Batalha praticamente nas mesmas\n"
	.string "condições que você.$"

BattleFrontier_Lounge2_Text_PikeQueenIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é uma TREINADORA\n"
	.string "assustadora chamada RAINHA DA LANÇA.$"

BattleFrontier_Lounge2_Text_PikeQueenSilverMons::
	.string "Já enfrentou a RAINHA DA LANÇA?\p"
	.string "Quando está de bom humor, dizem que ela\n"
	.string "usa estes três POKéMON:\p"
	.string "Um POKéMON COBRA-PRESA do tipo VENENO,\n"
	.string "um POKéMON BOLOR de INSETO e PEDRA e\l"
	.string "um POKéMON TERNURA do tipo ÁGUA.$"

BattleFrontier_Lounge2_Text_PikeQueenGoldMons::
	.string "Já enfrentou a RAINHA DA LANÇA quando\n"
	.string "ela está séria?\p"
	.string "Quando está bem irritada, dizem que ela\n"
	.string "usa estes três POKéMON:\p"
	.string "Um POKéMON COBRA-PRESA do tipo VENENO,\n"
	.string "um POKéMON COBRA DE FERRO de AÇO e\l"
	.string "TERRA e um POKéMON ATROZ de ÁGUA e\l"
	.string "VOADOR.$"

BattleFrontier_Lounge2_Text_ArenaTycoonIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é uma TREINADORA\n"
	.string "fofa chamada MAGNATA DA ARENA.$"

BattleFrontier_Lounge2_Text_ArenaTycoonSilverMons::
	.string "Já enfrentou a MAGNATA DA ARENA?\p"
	.string "Quando mede a força do oponente, dizem\n"
	.string "que ela usa estes POKéMON:\p"
	.string "Um POKéMON UM CHIFRE de INSETO e LUTA,\n"
	.string "um POKéMON LUAR do tipo SOMBRIO e um\l"
	.string "POKéMON CASCA de INSETO e FANTASMA.$"

BattleFrontier_Lounge2_Text_ArenaTycoonGoldMons::
	.string "Já enfrentou a MAGNATA DA ARENA\n"
	.string "quando ela está séria?\p"
	.string "Quando batalha para valer, dizem que\n"
	.string "ela usa estes POKéMON:\p"
	.string "Um POKéMON LUAR do tipo SOMBRIO, um\n"
	.string "POKéMON SOMBRA de FANTASMA e VENENO e\l"
	.string "um POKéMON COGUMELO de PLANTA e LUTA.$"

BattleFrontier_Lounge2_Text_PalaceMavenIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é um TREINADOR\n"
	.string "sinistro chamado SÁBIO DO PALÁCIO.$"

BattleFrontier_Lounge2_Text_PalaceMavenSilverMons::
	.string "Já enfrentou o SÁBIO DO PALÁCIO?\p"
	.string "Quando testa o espírito do oponente,\n"
	.string "dizem que ele usa estes POKéMON:\p"
	.string "Um POKéMON MORCEGO de VENENO e VOADOR,\n"
	.string "um POKéMON PREGUIÇOSO do tipo NORMAL e\l"
	.string "um POKéMON TRANSPORTE de ÁGUA e GELO.$"

BattleFrontier_Lounge2_Text_PalaceMavenGoldMons::
	.string "Já enfrentou o SÁBIO DO PALÁCIO\n"
	.string "quando ele está sério?\p"
	.string "Quando põe toda a força na batalha,\n"
	.string "dizem que ele usa estes POKéMON:\p"
	.string "Um POKéMON LENDÁRIO do tipo FOGO, um\n"
	.string "POKéMON PREGUIÇOSO do tipo NORMAL e um\l"
	.string "POKéMON AURORA do tipo ÁGUA.$"

BattleFrontier_Lounge2_Text_PyramidKingIsThere::
	.string "Aposto que você não sabia!\p"
	.string "Um dos melhores TREINADORES, que o\n"
	.string "SCOTT chama de CÉREBROS DA FRENTE,\l"
	.string "está lá.\p"
	.string "Quem comanda o lugar é um TREINADOR\n"
	.string "ardente chamado REI DA PIRÂMIDE.$"

BattleFrontier_Lounge2_Text_PyramidKingSilverMons::
	.string "Já enfrentou o REI DA PIRÂMIDE?\p"
	.string "Quando testa o poder do oponente,\n"
	.string "parece que ele usa estes POKéMON:\p"
	.string "Um POKéMON PICO ROCHOSO do tipo PEDRA,\n"
	.string "um POKéMON ICEBERG do tipo GELO e um\l"
	.string "POKéMON FERRO do tipo AÇO.$"

BattleFrontier_Lounge2_Text_PyramidKingGoldMons::
	.string "Já enfrentou o REI DA PIRÂMIDE quando\n"
	.string "ele está sério?\p"
	.string "Quando está fervendo de poder, parece\n"
	.string "que ele usa estes POKéMON:\p"
	.string "Um POKéMON CONGELANTE de GELO e\n"
	.string "VOADOR, um POKéMON ELÉTRICO de\l"
	.string "ELÉTRICO e VOADOR e um POKéMON CHAMA\l"
	.string "de FOGO e VOADOR.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice1::
	.string "Claro, há vários lugares com BATALHAS\n"
	.string "EM DUPLA.\p"
	.string "Mas as SALAS DE BATALHA EM DUPLA da\n"
	.string "TORRE DE BATALHA são, tipo, o básico!\p"
	.string "É lá que se aprende como são as\n"
	.string "BATALHAS EM DUPLA aqui na FRENTE DE\l"
	.string "BATALHA.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice2::
	.string "Tome cuidado nas batalhas daqui.\p"
	.string "Ouvi dizer que há TREINADORES com\n"
	.string "estratégias criadas só para BATALHAS\l"
	.string "EM DUPLA.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice3::
	.string "Quando tiver confiança nas BATALHAS EM\n"
	.string "DUPLA daqui, pense em desafiar os\l"
	.string "outros lugares que também as oferecem.$"

BattleFrontier_Lounge2_Text_MultiBattleAdvice::
	.string "Todo tipo de TREINADOR se reúne no\n"
	.string "SALÃO DE BATALHA.\p"
	.string "Imagine só: você pode encontrar amigos\n"
	.string "ou seguidores! Olhe com atenção!$"

BattleFrontier_Lounge2_Text_LinkMultiBattleAdvice::
	.string "Se estiver com um amigo, vá à SALA DE\n"
	.string "BATALHA MULTI CONECTADA.\p"
	.string "Jogando com um amigo forte, pode\n"
	.string "esperar oponentes fortes!$"

BattleFrontier_Lounge2_Text_NewsGatheringPower::
	.string "Que poder incrível para juntar\n"
	.string "notícias! Meu mentor é único!$"

BattleFrontier_Lounge2_Text_AmazingPowersOfObservation::
	.string "Que poder incrível de observação! Meu\n"
	.string "mentor é único!$"

BattleFrontier_Lounge2_Text_AmazingPowerOfPersuasion::
	.string "Que poder incrível de persuasão! Meu\n"
	.string "mentor é único!$"

BattleFrontier_Lounge2_Text_ThisPlaceIsScaringMe::
	.string "…Que lugar é este? Está me dando medo…$"

