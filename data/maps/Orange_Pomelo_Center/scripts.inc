Orange_Pomelo_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Pomelo_Center_OnTransition
	.byte 0

Orange_Pomelo_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_POMELO
	end

Orange_Pomelo_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Pomelo_Center_EventScript_Guest::
	msgbox Orange_Pomelo_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Pomelo_Center_EventScript_Guest_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

Orange_Pomelo_Center_EventScript_Guest2::
	msgbox Orange_Pomelo_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Pomelo_Center_EventScript_Guest2_Text::
	.string "O meu filho partiu com um POKéMON só.\n"
	.string "Voltou com seis e um diploma.$"

