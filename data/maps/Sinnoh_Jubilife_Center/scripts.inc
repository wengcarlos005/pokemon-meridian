Sinnoh_Jubilife_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Jubilife_Center_OnTransition
	.byte 0

Sinnoh_Jubilife_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_JUBILIFE
	end

Sinnoh_Jubilife_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Jubilife_Center_EventScript_Guest::
	msgbox Sinnoh_Jubilife_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Jubilife_Center_EventScript_Guest_Text::
	.string "A MEGA EVOLUÇÃO pede uma pedra e muita\n"
	.string "confiança. Mais confiança que pedra.$"

Sinnoh_Jubilife_Center_EventScript_Guest2::
	msgbox Sinnoh_Jubilife_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Jubilife_Center_EventScript_Guest2_Text::
	.string "Um POKéMON de outra região sempre\n"
	.string "estranha o clima. Mas eles se adaptam\l"
	.string "rápido.$"

