Galar_Hammerlocke_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Hammerlocke_Center_OnTransition
	.byte 0

Galar_Hammerlocke_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_HAMMERLOCKE
	end

Galar_Hammerlocke_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Hammerlocke_Center_EventScript_Guest::
	msgbox Galar_Hammerlocke_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_Center_EventScript_Guest_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

Galar_Hammerlocke_Center_EventScript_Guest2::
	msgbox Galar_Hammerlocke_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_Center_EventScript_Guest2_Text::
	.string "Tem um POKéMON que só gosta de quem\n"
	.string "fala baixinho com ele.$"

