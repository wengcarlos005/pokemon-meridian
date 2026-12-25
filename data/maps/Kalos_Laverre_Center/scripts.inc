Kalos_Laverre_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Laverre_Center_OnTransition
	.byte 0

Kalos_Laverre_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_LAVERRE
	end

Kalos_Laverre_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Laverre_Center_EventScript_Guest::
	msgbox Kalos_Laverre_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Laverre_Center_EventScript_Guest_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

Kalos_Laverre_Center_EventScript_Guest2::
	msgbox Kalos_Laverre_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Laverre_Center_EventScript_Guest2_Text::
	.string "Segure B para andar devagar. O jogo já\n"
	.string "corre por você!$"

