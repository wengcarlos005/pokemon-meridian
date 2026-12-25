Alola_Konikoni_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Konikoni_Center_OnTransition
	.byte 0

Alola_Konikoni_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_KONIKONI
	end

Alola_Konikoni_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Konikoni_Center_EventScript_Guest::
	msgbox Alola_Konikoni_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Konikoni_Center_EventScript_Guest_Text::
	.string "Cada INSÍGNIA abre uma estrada nova. É\n"
	.string "assim que a LIGA cuida de todos.$"

Alola_Konikoni_Center_EventScript_Guest2::
	msgbox Alola_Konikoni_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Konikoni_Center_EventScript_Guest2_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

