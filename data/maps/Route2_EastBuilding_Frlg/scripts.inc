.equ REQUIRED_SEEN_MONS, 10

Route2_EastBuilding_Frlg_MapScripts::
	.byte 0

Route2_EastBuilding_EventScript_Aide::
	lock
	faceplayer
	call Route2_EastBuilding_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_HM05, Route2_EastBuilding_EventScript_AlreadyGotHM05
	msgbox Route2_EastBuilding_Text_GiveHM05IfSeen10Mons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route2_EastBuilding_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, REQUIRED_SEEN_MONS, Aide_EventScript_HaventCaughtEnough
	msgbox Route2_EastBuilding_Text_GreatHereYouGo
	checkitemspace ITEM_HM05
	goto_if_eq VAR_RESULT, FALSE, Aide_EventScript_NoRoomForItem
	giveitem_msg Route2_EastBuilding_Text_ReceivedHM05FromAide, ITEM_HM05
	setflag FLAG_GOT_HM05
	msgbox Route2_EastBuilding_Text_ExplainHM05
	release
	end

Route2_EastBuilding_EventScript_AlreadyGotHM05::
	msgbox Route2_EastBuilding_Text_ExplainHM05
	release
	end

Route2_EastBuilding_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, REQUIRED_SEEN_MONS
	bufferitemname STR_VAR_2, ITEM_HM05
	return

Route2_EastBuilding_EventScript_Rocker::
	msgbox Route2_EastBuilding_Text_CanGetThroughRockTunnel, MSGBOX_NPC
	end

Route2_EastBuilding_Text_GiveHM05IfSeen10Mons::
	.string "Oi! Lembra de mim? Sou assistente do\n"
	.string "PROF. OAK.\p"
	.string "Se a sua POKéDEX tiver dados completos\n"
	.string "de dez espécies, tenho um prêmio para\l"
	.string "você.\p"
	.string "O PROF. OAK me confiou a HM05 para lhe\n"
	.string "entregar.\p"
	.string "Então, {PLAYER}, me diga:\p"
	.string "você já reuniu dados de pelo menos dez\n"
	.string "espécies de POKéMON?$"

Route2_EastBuilding_Text_GreatHereYouGo::
	.string "Ótimo! Você já teve {STR_VAR_3}\n"
	.string "espécies de POKéMON!\p"
	.string "Parabéns! Aqui está!$"

Route2_EastBuilding_Text_ReceivedHM05FromAide::
	.string "{PLAYER} recebeu a HM05 do ASSISTENTE.$"

Route2_EastBuilding_Text_ExplainHM05::
	.string "A HM05 contém o golpe FLASH.\p"
	.string "FLASH ilumina até a caverna mais\n"
	.string "escura.$"

Route2_EastBuilding_Text_CanGetThroughRockTunnel::
	.string "Com um POKéMON que saiba FLASH, dá para\n"
	.string "atravessar o ROCK TUNNEL.$"

