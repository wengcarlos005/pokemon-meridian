Orange_Valencia_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Valencia_Center_OnTransition
	.byte 0

Orange_Valencia_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_VALENCIA
	end

Orange_Valencia_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Valencia_Center_EventScript_Guest::
	msgbox Orange_Valencia_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Valencia_Center_EventScript_Guest_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

Orange_Valencia_Center_EventScript_Guest2::
	msgbox Orange_Valencia_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Valencia_Center_EventScript_Guest2_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

