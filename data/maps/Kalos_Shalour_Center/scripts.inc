Kalos_Shalour_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Shalour_Center_OnTransition
	.byte 0

Kalos_Shalour_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_SHALOUR
	end

Kalos_Shalour_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Shalour_Center_EventScript_Guest::
	msgbox Kalos_Shalour_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Shalour_Center_EventScript_Guest_Text::
	.string "Eu troquei um POKéMON com um\n"
	.string "marinheiro. Ele jurou que vinha das\l"
	.string "ILHAS LARANJA!$"

Kalos_Shalour_Center_EventScript_Guest2::
	msgbox Kalos_Shalour_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Shalour_Center_EventScript_Guest2_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

