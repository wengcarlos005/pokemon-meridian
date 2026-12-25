Kalos_Santalune_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Santalune_Center_OnTransition
	.byte 0

Kalos_Santalune_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_SANTALUNE
	end

Kalos_Santalune_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Santalune_Center_EventScript_Guest::
	msgbox Kalos_Santalune_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Santalune_Center_EventScript_Guest_Text::
	.string "Um POKéMON de outra região sempre\n"
	.string "estranha o clima. Mas eles se adaptam\l"
	.string "rápido.$"

Kalos_Santalune_Center_EventScript_Guest2::
	msgbox Kalos_Santalune_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Santalune_Center_EventScript_Guest2_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

