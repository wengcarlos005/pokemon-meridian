SixIsland_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_OnTransition
	.byte 0

SixIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SIX_ISLAND
	end

SixIsland_EventScript_Hiker::
	msgbox SixIsland_Text_ThatWayToWaterPathRuinValley, MSGBOX_NPC
	end

SixIsland_EventScript_Boy::
	msgbox SixIsland_Text_SkyAtNightIsFantastic, MSGBOX_NPC
	end

SixIsland_EventScript_IslandSign::
	msgbox SixIsland_Text_IslandSign, MSGBOX_SIGN
	end

SixIsland_Text_IslandSign::
	.string "SIX ISLAND Ilha Fortune, da Sabedoria\n"
	.string "Antiga$"

SixIsland_Text_ThatWayToWaterPathRuinValley::
	.string "Siga por aqui e vai chegar ao WATER\n"
	.string "PATH.\p"
	.string "Continue por ele até o RUIN VALLEY.$"

SixIsland_Text_SkyAtNightIsFantastic::
	.string "Tão longe da cidade, o céu à noite é\n"
	.string "fantástico.$"

