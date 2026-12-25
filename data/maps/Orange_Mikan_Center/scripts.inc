Orange_Mikan_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Mikan_Center_OnTransition
	.byte 0

Orange_Mikan_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_MIKAN
	end

Orange_Mikan_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Mikan_Center_EventScript_Guest::
	msgbox Orange_Mikan_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Mikan_Center_EventScript_Guest_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

Orange_Mikan_Center_EventScript_Guest2::
	msgbox Orange_Mikan_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Mikan_Center_EventScript_Guest2_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

