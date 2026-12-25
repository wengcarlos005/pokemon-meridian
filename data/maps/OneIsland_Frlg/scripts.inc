OneIsland_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_OnFrame
	.byte 0

OneIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_ONE_ISLAND
	end

OneIsland_OnFrame::
	map_script_2 VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 2, OneIsland_EventScript_EnterOneIslandFirstTime
	.2byte 0

OneIsland_EventScript_EnterOneIslandFirstTime::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerExitHarbor
	waitmovement 0
	msgbox OneIsland_Text_BillLetsGoSeeCelio
	closemessage
	applymovement LOCALID_ONE_ISLAND_BILL, OneIsland_Movement_BillWalkToPokeCenter
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerWalkToPokeCenter
	waitmovement 0
	opendoor 14, 5
	waitdooranim
	applymovement LOCALID_ONE_ISLAND_BILL, OneIsland_Movement_BillEnterPokeCenter
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerEnterPokeCenter
	waitmovement 0
	closedoor 14, 5
	waitdooranim
	removeobject LOCALID_ONE_ISLAND_BILL
	setvar VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 3
	warp MAP_ONE_ISLAND_POKEMON_CENTER_1F, 9, 9
	waitstate
	releaseall
	end

	.macro walk_to_pokecenter
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	.endm

OneIsland_Movement_PlayerWalkToPokeCenter::
	walk_up
	walk_to_pokecenter
	step_end

OneIsland_Movement_PlayerEnterPokeCenter::
	walk_up
	walk_up
	set_invisible
	step_end

OneIsland_Movement_PlayerExitHarbor::
	walk_up
	step_end

OneIsland_Movement_BillWalkToPokeCenter::
	walk_to_pokecenter
	walk_up
	step_end

OneIsland_Movement_BillEnterPokeCenter::
	walk_up
	set_invisible
	step_end

OneIsland_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_IS_CHAMPION, OneIsland_EventScript_OldManLinkHoenn
	goto_if_set FLAG_SEVII_DETOUR_FINISHED, OneIsland_EventScript_OldManLinkKanto
	msgbox OneIsland_Text_LuckyToHaveCelioHere
	release
	end

OneIsland_EventScript_OldManLinkKanto::
	msgbox OneIsland_Text_HavePCLinkageWithKanto
	release
	end

OneIsland_EventScript_OldManLinkHoenn::
	msgbox OneIsland_Text_HavePCLinkageWithHoenn
	release
	end

OneIsland_EventScript_BaldingMan::
	msgbox OneIsland_Text_IsntWarmClimateHereGreat, MSGBOX_NPC
	end

OneIsland_EventScript_IslandSign::
	msgbox OneIsland_Text_IslandSign, MSGBOX_SIGN
	end

OneIsland_EventScript_PokemonNetCenterSign::
	msgbox OneIsland_Text_PokemonNetCenterSign, MSGBOX_SIGN
	end

OneIsland_Text_BillLetsGoSeeCelio::
	.string "BILL: Chegamos! Esta é ONE ISLAND.\p"
	.string "Há várias ilhas por aqui, e esta é uma\n"
	.string "delas.\p"
	.string "Meu amigo CELIO mandou o barco me\n"
	.string "buscar.\p"
	.string "Ele cuida sozinho da rede de PCs da ilha.\p"
	.string "…Por que estou contando isso agora?\n"
	.string "Vamos logo ver o CELIO!$"

Text_WhereDoYouWantToSail::
	.string "Ó de bordo! Para onde quer navegar?$"

OneIsland_Text_LuckyToHaveCelioHere::
	.string "Cá estamos nós, numa ilha no meio do\n"
	.string "nada.\p"
	.string "Temos sorte de ter um rapaz direito\n"
	.string "como o CELIO aqui.\p"
	.string "Minha neta ficou alvoroçada com o amigo\n"
	.string "dele.\p"
	.string "Um tal de POKéMANÍACO famoso?\p"
	.string "Não sei o que é isso, mas o CELIO é um\n"
	.string "grande homem!$"

OneIsland_Text_HavePCLinkageWithKanto::
	.string "Minha neta ficou alvoroçada com uma\n"
	.string "novidade.\p"
	.string "Diz que agora nossos PCs se conectam\n"
	.string "com os de KANTO.\p"
	.string "Não sei o que é isso, mas o CELIO é um\n"
	.string "grande homem!$"

OneIsland_Text_HavePCLinkageWithHoenn::
	.string "Minha neta ficou alvoroçada com uma\n"
	.string "novidade.\p"
	.string "Diz que enfim nossos PCs se conectam\n"
	.string "com os de HOENN.\p"
	.string "Não sei o que é isso, mas o CELIO é um\n"
	.string "grande homem.\p"
	.string "Daria um ótimo marido para a minha neta!$"

OneIsland_Text_IslandSign::
	.string "ONE ISLAND Os Amigos se Reúnem na Ilha\n"
	.string "Knot$"

OneIsland_Text_PokemonNetCenterSign::
	.string "Expandindo o Mundo POKéMON! CENTRO DE\n"
	.string "REDE POKéMON$"

@ Unused
OneIsland_Text_ReturnToCinnabar::
	.string "グレンタウンに　もどりますか？$"

OneIsland_Text_IsntWarmClimateHereGreat::
	.string "Oi, veio fazer turismo? O clima quente\n"
	.string "daqui não é ótimo?$"

