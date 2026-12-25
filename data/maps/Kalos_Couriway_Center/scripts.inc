Kalos_Couriway_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Couriway_Center_OnTransition
	.byte 0

Kalos_Couriway_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_COURIWAY
	end

Kalos_Couriway_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Couriway_Center_EventScript_Guest::
	msgbox Kalos_Couriway_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Couriway_Center_EventScript_Guest_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

Kalos_Couriway_Center_EventScript_Guest2::
	msgbox Kalos_Couriway_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Couriway_Center_EventScript_Guest2_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

