Route114_FossilManiacsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_FossilManiacsHouse_OnTransition
	.byte 0

Route114_FossilManiacsHouse_OnTransition:
	setflag FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE
	end

Route114_FossilManiacsHouse_EventScript_FossilManiacsBrother::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_DIG, Route114_FossilManiacsHouse_EventScript_ReceivedDig
	msgbox Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother, MSGBOX_DEFAULT
	giveitem ITEM_TM_DIG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_DIG
	release
	end

Route114_FossilManiacsHouse_EventScript_ReceivedDig::
	msgbox Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsHouse_EventScript_RockDisplay::
	msgbox Route114_FossilManiacsHouse_Text_RocksFillDisplayCase, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_EventScript_Bookshelf::
	msgbox Route114_FossilManiacsHouse_Text_CrammedWithBooks, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother:
	.string "Meu irmão mais velho é o MANÍACO POR\n"
	.string "FÓSSEIS… É um cara legal que ama\l"
	.string "FÓSSEIS…\p"
	.string "Também ama cavar buracos… Cavou este\n"
	.string "aqui sozinho…\p"
	.string "Fique com isto para CAVAR buracos igual\n"
	.string "ao meu irmão…$"

Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance:
	.string "Se um POKéMON usar DIG numa caverna,\n"
	.string "você volta para a entrada…$"

Route114_FossilManiacsHouse_Text_RocksFillDisplayCase:
	.string "Pedras de formas curiosas enchem a\n"
	.string "vitrine…$"

Route114_FossilManiacsHouse_Text_CrammedWithBooks:
	.string "A COMPOSIÇÃO DAS CAMADAS… COMO A\n"
	.string "CHUVA MOLDA A TERRA… PEDRAS, SOLO E\l"
	.string "ROCHA…\p"
	.string "Está abarrotada de livros.$"

