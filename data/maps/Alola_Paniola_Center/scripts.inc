Alola_Paniola_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Paniola_Center_OnTransition
	.byte 0

Alola_Paniola_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_PANIOLA
	end

Alola_Paniola_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Paniola_Center_EventScript_Guest::
	msgbox Alola_Paniola_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Paniola_Center_EventScript_Guest_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

Alola_Paniola_Center_EventScript_Guest2::
	msgbox Alola_Paniola_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Paniola_Center_EventScript_Guest2_Text::
	.string "Um amigo meu ganhou um filhote raro só\n"
	.string "por visitar todas as casas da cidade.$"

