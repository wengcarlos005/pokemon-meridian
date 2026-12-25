Alola_Po_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Po_Center_OnTransition
	.byte 0

Alola_Po_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_PO
	end

Alola_Po_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Po_Center_EventScript_Guest::
	msgbox Alola_Po_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Po_Center_EventScript_Guest_Text::
	.string "A MEGA EVOLUÇÃO pede uma pedra e muita\n"
	.string "confiança. Mais confiança que pedra.$"

Alola_Po_Center_EventScript_Guest2::
	msgbox Alola_Po_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Po_Center_EventScript_Guest2_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

