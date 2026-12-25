Orange_Kumquat_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Kumquat_Center_OnTransition
	.byte 0

Orange_Kumquat_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_KUMQUAT
	end

Orange_Kumquat_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Kumquat_Center_EventScript_Guest::
	msgbox Orange_Kumquat_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Kumquat_Center_EventScript_Guest_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

Orange_Kumquat_Center_EventScript_Guest2::
	msgbox Orange_Kumquat_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Kumquat_Center_EventScript_Guest2_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

