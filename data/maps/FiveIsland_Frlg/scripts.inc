FiveIsland_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_OnTransition
	.byte 0

FiveIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_FIVE_ISLAND
	end

FiveIsland_EventScript_IslandSign::
	msgbox FiveIsland_Text_IslandSign, MSGBOX_SIGN
	end

FiveIsland_EventScript_BugCatcher::
	msgbox FiveIsland_Text_WeirdBuildingInMeadow, MSGBOX_NPC
	end

FiveIsland_EventScript_Fisher::
	msgbox FiveIsland_Text_BeenGettingBusierAroundHere, MSGBOX_NPC
	end

FiveIsland_Text_IslandSign::
	.string "FIVE ISLAND Ilha Chrono: Aonde o Tempo\n"
	.string "Vai$"

FiveIsland_Text_WeirdBuildingInMeadow::
	.string "Que droga. Eu queria brincar no MEADOW.\p"
	.string "Mas ergueram um prédio esquisito lá, e\n"
	.string "não dá mais.$"

FiveIsland_Text_BeenGettingBusierAroundHere::
	.string "Anda mais movimentado por estas\n"
	.string "bandas.\p"
	.string "E eu não tenho pescado muita coisa boa.$"

