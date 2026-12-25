.equ REQUIRED_CAUGHT_MONS, 40

Route16_NorthEntrance_2F_Frlg_MapScripts::
	.byte 0

Route16_NorthEntrance_2F_EventScript_LittleBoy::
	msgbox Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LittleGirl::
	msgbox Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_EventScript_RightBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_LongPathOverWater, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_AMULET_COIN_FROM_OAKS_AIDE, Route16_NorthEntrance_2F_EventScript_AlreadyGotAmuletCoin
	msgbox Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, REQUIRED_CAUGHT_MONS, Aide_EventScript_HaventCaughtEnough
	msgbox Route16_NorthEntrance_2F_Text_GreatHereYouGo
	checkitemspace ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Aide_EventScript_NoRoomForItem
	giveitem_msg Route16_NorthEntrance_2F_Text_ReceivedAmuletCoinFromAide, ITEM_AMULET_COIN
	setflag FLAG_GOT_AMULET_COIN_FROM_OAKS_AIDE
	msgbox Route16_NorthEntrance_2F_Text_ExplainAmuletCoin
	release
	end

Route16_NorthEntrance_2F_EventScript_AlreadyGotAmuletCoin::
	msgbox Route16_NorthEntrance_2F_Text_ExplainAmuletCoin
	release
	end

Route16_NorthEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, REQUIRED_CAUGHT_MONS
	bufferitemname STR_VAR_2, ITEM_AMULET_COIN
	return

Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend::
	.string "Estou passeando de bicicleta nova com\n"
	.string "minha namorada.$"

Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes::
	.string "Vamos pedalar juntos nas bicicletas\n"
	.string "novas.$"

Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "É a LOJA DE DEPARTAMENTOS de CELADON!$"

Route16_NorthEntrance_2F_Text_LongPathOverWater::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "Há um longo caminho sobre a água, bem\n"
	.string "longe.$"

Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40::
	.string "Oi! Lembra de mim? Sou um dos AJUDANTES\n"
	.string "do PROF. OAK.\p"
	.string "Se a sua POKéDEX tiver dados completos\n"
	.string "de 40 espécies, devo lhe dar uma\l"
	.string "recompensa.\p"
	.string "O PROF. OAK me confiou uma AMULET COIN\n"
	.string "para você.\p"
	.string "Então, {PLAYER}, me diga.\p"
	.string "Já reuniu dados de pelo menos 40 tipos\n"
	.string "de POKéMON?$"

Route16_NorthEntrance_2F_Text_GreatHereYouGo::
	.string "Ótimo! Você já teve {STR_VAR_3} tipos\n"
	.string "de POKéMON!\p"
	.string "Parabéns! Aqui está!$"

Route16_NorthEntrance_2F_Text_ReceivedAmuletCoinFromAide::
	.string "{PLAYER} recebeu a AMULET COIN do\n"
	.string "AJUDANTE.$"

Route16_NorthEntrance_2F_Text_ExplainAmuletCoin::
	.string "AMULET COIN é um item para um POKéMON\n"
	.string "segurar.\p"
	.string "Se ele participar de uma batalha\n"
	.string "vencida, você ganha mais dinheiro.$"

