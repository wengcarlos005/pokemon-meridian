Sinnoh_Snowpoint_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Snowpoint_Center_OnTransition
	.byte 0

Sinnoh_Snowpoint_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_SNOWPOINT
	end

Sinnoh_Snowpoint_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Snowpoint_Center_EventScript_Guest::
	msgbox Sinnoh_Snowpoint_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Snowpoint_Center_EventScript_Guest_Text::
	.string "Eu troquei um POKéMON com um\n"
	.string "marinheiro. Ele jurou que vinha das\l"
	.string "ILHAS LARANJA!$"

Sinnoh_Snowpoint_Center_EventScript_Guest2::
	msgbox Sinnoh_Snowpoint_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Snowpoint_Center_EventScript_Guest2_Text::
	.string "Cada INSÍGNIA abre uma estrada nova. É\n"
	.string "assim que a LIGA cuida de todos.$"

