CeladonCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_OnTransition
	.byte 0

CeladonCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_CELADON_CITY
	end

CeladonCity_EventScript_LittleGirl::
	msgbox CeladonCity_Text_GotMyKoffingInCinnabar, MSGBOX_NPC
	end

CeladonCity_EventScript_OldMan1::
	lock
	msgbox CeladonCity_Text_GymIsGreatFullOfWomen
	release
	end

CeladonCity_EventScript_Woman::
	msgbox CeladonCity_Text_GameCornerIsBadForCitysImage, MSGBOX_NPC
	end

CeladonCity_EventScript_OldMan2::
	msgbox CeladonCity_Text_BlewItAllAtSlots, MSGBOX_NPC
	end

CeladonCity_EventScript_SoftboiledTutor::
	goto EventScript_SoftboiledTutor
	end

CeladonCity_EventScript_FatMan::
	lock
	faceplayer
	msgbox CeladonCity_Text_MyTrustedPalPoliwrath
	closemessage
	applymovement LOCALID_CELADON_FAT_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeladonCity_EventScript_Poliwrath::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_POLIWRATH, CRY_MODE_NORMAL
	msgbox CeladonCity_Text_Poliwrath
	closemessage
	waitmoncry
	applymovement LOCALID_CELADON_POLIWRATH, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeladonCity_EventScript_RocketGrunt1::
	msgbox CeladonCity_Text_KeepOutOfTeamRocketsWay, MSGBOX_NPC
	end

CeladonCity_EventScript_RocketGrunt2::
	msgbox CeladonCity_Text_GetLostOrIllPunchYou, MSGBOX_NPC
	end

CeladonCity_EventScript_Boy::
	msgbox CeladonCity_Text_ScaldedTongueOnTea, MSGBOX_NPC
	end

CeladonCity_EventScript_SilphCoScientist::
	msgbox CeladonCity_Text_SomeoneStoleSilphScope, MSGBOX_NPC
	end

CeladonCity_EventScript_TrainerTips1::
	msgbox CeladonCity_Text_ExplainXAccuracyDireHit, MSGBOX_SIGN
	end

CeladonCity_EventScript_CitySign::
	msgbox CeladonCity_Text_CitySign, MSGBOX_SIGN
	end

CeladonCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_ERIKA, 0
	msgbox CeladonCity_Text_GymSign
	releaseall
	end

CeladonCity_EventScript_MansionSign::
	msgbox CeladonCity_Text_MansionSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_DeptStoreSign::
	msgbox CeladonCity_Text_DeptStoreSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_TrainerTips2::
	msgbox CeladonCity_Text_GuardSpecProtectsFromStatus, MSGBOX_SIGN
	end

CeladonCity_EventScript_PrizeExchangeSign::
	msgbox CeladonCity_Text_PrizeExchangeSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_GameCornerSign::
	msgbox CeladonCity_Text_GameCornerSign, MSGBOX_SIGN
	end

CeladonCity_Text_GotMyKoffingInCinnabar::
	.string "Peguei meu KOFFING em CINNABAR.\p"
	.string "Ele costuma ser bonzinho, mas solta\n"
	.string "veneno quando fica bravo.$"

CeladonCity_Text_GymIsGreatFullOfWomen::
	.string "Hehe! Este GINÁSIO é ótimo! É cheio de\n"
	.string "mulheres!$"

CeladonCity_Text_GameCornerIsBadForCitysImage::
	.string "CELADON se orgulha de manter a cidade\n"
	.string "bonita.\p"
	.string "Por isso o novo CASSINO faz mal à\n"
	.string "imagem da cidade.$"

CeladonCity_Text_BlewItAllAtSlots::
	.string "Aai… Perdi tudo nos caça-níqueis!\p"
	.string "Eu devia ter trocado minhas FICHAS por\n"
	.string "prêmios!$"

CeladonCity_Text_MyTrustedPalPoliwrath::
	.string "Este é meu parceiro de confiança, o\n"
	.string "POLIWRATH.\p"
	.string "Ele evoluiu de POLIWHIRL quando usei\n"
	.string "uma WATER STONE.$"

CeladonCity_Text_Poliwrath::
	.string "POLIWRATH: Ribi ribit!$"

CeladonCity_Text_GetLostOrIllPunchYou::
	.string "Está olhando o quê? Suma daqui ou leva\n"
	.string "um soco.$"

CeladonCity_Text_KeepOutOfTeamRocketsWay::
	.string "Saia do caminho da EQUIPE ROCKET!$"

CeladonCity_Text_ExplainXAccuracyDireHit::
	.string "DICAS DE TREINADOR\p"
	.string "X ACCURACY aumenta a precisão dos\n"
	.string "golpes.\p"
	.string "DIRE HIT aumenta a chance de golpes\n"
	.string "críticos.\p"
	.string "Compre seus itens na LOJA DE\n"
	.string "DEPARTAMENTOS de CELADON!$"

CeladonCity_Text_CitySign::
	.string "CELADON CITY A Cidade dos Sonhos de\n"
	.string "Arco-Íris$"

CeladonCity_Text_GymSign::
	.string "GINÁSIO POKéMON DE CELADON CITY\n"
	.string "LÍDER: ERIKA A Princesa que Ama a\l"
	.string "Natureza!$"

CeladonCity_Text_MansionSign::
	.string "MANSÃO DE CELADON$"

CeladonCity_Text_DeptStoreSign::
	.string "Encontre o que precisa na LOJA DE\n"
	.string "DEPARTAMENTOS de CELADON!$"

CeladonCity_Text_GuardSpecProtectsFromStatus::
	.string "DICAS DE TREINADOR\p"
	.string "GUARD SPEC. protege os POKéMON de\n"
	.string "golpes que reduzem atributos na\l"
	.string "batalha.\p"
	.string "Compre seus itens na LOJA DE\n"
	.string "DEPARTAMENTOS de CELADON!$"

CeladonCity_Text_PrizeExchangeSign::
	.string "Troque FICHAS por prêmios! TROCA DE\n"
	.string "PRÊMIOS$"

CeladonCity_Text_GameCornerSign::
	.string "CASSINO ROCKET O parquinho dos\n"
	.string "adultos!$"

CeladonCity_Text_ScaldedTongueOnTea::
	.string "Aaai, ui… Queimei a língua!\p"
	.string "Uma senhora gentil da MANSÃO me deu um\n"
	.string "TEA.\p"
	.string "Mas estava fervendo! Tem que esfriar\n"
	.string "antes de beber.$"

Text_SoftboiledTeach::
	.string "Olá!\p"
	.string "Já vi você por aí, mas nunca tivemos\n"
	.string "chance de conversar.\p"
	.string "Deve ter sido a sorte que enfim nos\n"
	.string "juntou.\p"
	.string "Para comemorar, quero ensinar o golpe\n"
	.string "SOFTBOILED.$"

Text_SoftboiledDeclined::
	.string "Vou ficar sempre de olho em você.\p"
	.string "Espero que a gente converse de novo.$"

Text_SoftboiledWhichMon::
	.string "Então, qual POKéMON vai aprender\n"
	.string "SOFTBOILED?$"

Text_SoftboiledTaught::
	.string "Desejo a você toda a sorte do mundo!$"

CeladonCity_Text_SomeoneStoleSilphScope::
	.string "Ah, o que eu faço agora…\p"
	.string "Alguém roubou o nosso SILPH SCOPE.\p"
	.string "O ladrão veio correndo para cá, tenho\n"
	.string "certeza.\p"
	.string "Mas eu o perdi de vista! Para onde ele\n"
	.string "foi?$"

