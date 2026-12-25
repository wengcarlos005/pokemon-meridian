Alola_Heahea_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Heahea_Center_OnTransition
	.byte 0

Alola_Heahea_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_HEAHEA
	end

Alola_Heahea_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Heahea_Center_EventScript_Guest::
	msgbox Alola_Heahea_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Heahea_Center_EventScript_Guest_Text::
	.string "Segure B para andar devagar. O jogo já\n"
	.string "corre por você!$"

Alola_Heahea_Center_EventScript_Guest2::
	msgbox Alola_Heahea_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Heahea_Center_EventScript_Guest2_Text::
	.string "Um POKéMON de outra região sempre\n"
	.string "estranha o clima. Mas eles se adaptam\l"
	.string "rápido.$"

