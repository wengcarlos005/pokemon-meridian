CeruleanCity_House2_Frlg_MapScripts::
	.byte 0

CeruleanCity_House2_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM28_FROM_ROCKET, CeruleanCity_House2_EventScript_HikerGotTM28
	msgbox CeruleanCity_House2_Text_RocketsStoleTMForDig
	release
	end

CeruleanCity_House2_EventScript_HikerGotTM28::
	msgbox CeruleanCity_House2_Text_TeachDiglettDigWithoutTM
	release
	end

CeruleanCity_House2_EventScript_Lass::
	msgbox CeruleanCity_House2_Text_TeamRocketTryingToDigIntoNoGood, MSGBOX_NPC
	end

CeruleanCity_House2_EventScript_WallHole::
	msgbox CeruleanCity_House2_Text_TeamRocketLeftWayOut, MSGBOX_SIGN
	end

CeruleanCity_House2_Text_RocketsStoleTMForDig::
	.string "Aqueles ROCKETS miseráveis!\p"
	.string "Veja o que fizeram com a minha casa!\p"
	.string "Roubaram a TM que ensina os POKéMON a\n"
	.string "cavar com DIG!\p"
	.string "Eu ia usar em um MANKEY ou em um\n"
	.string "SANDSHREW…\p"
	.string "Aquilo me custou uma fortuna!$"

CeruleanCity_House2_Text_TeachDiglettDigWithoutTM::
	.string "O que está perdido, está perdido.\p"
	.string "Decidi ensinar DIG ao DIGLETT sem TM\n"
	.string "mesmo.$"

CeruleanCity_House2_Text_TeamRocketTryingToDigIntoNoGood::
	.string "A EQUIPE ROCKET deve estar cavando\n"
	.string "mais uma maldade!$"

CeruleanCity_House2_Text_TeamRocketLeftWayOut::
	.string "A EQUIPE ROCKET deixou uma saída!$"

