Kalos_Aquacorde_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Aquacorde_Center_OnTransition
	.byte 0

Kalos_Aquacorde_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_AQUACORDE
	end

Kalos_Aquacorde_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Aquacorde_Center_EventScript_Guest::
	msgbox Kalos_Aquacorde_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Aquacorde_Center_EventScript_Guest_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

Kalos_Aquacorde_Center_EventScript_Guest2::
	msgbox Kalos_Aquacorde_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Aquacorde_Center_EventScript_Guest2_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

