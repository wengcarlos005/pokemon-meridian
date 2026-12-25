Unova_Icirrus_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Icirrus_Center_OnTransition
	.byte 0

Unova_Icirrus_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_ICIRRUS
	end

Unova_Icirrus_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Icirrus_Center_EventScript_Guest::
	msgbox Unova_Icirrus_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Icirrus_Center_EventScript_Guest_Text::
	.string "Cada INSÍGNIA abre uma estrada nova. É\n"
	.string "assim que a LIGA cuida de todos.$"

Unova_Icirrus_Center_EventScript_Guest2::
	msgbox Unova_Icirrus_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Icirrus_Center_EventScript_Guest2_Text::
	.string "Descansar também é treinar. Foi o que a\n"
	.string "enfermeira me disse.$"

