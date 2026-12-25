Sinnoh_Canalave_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Canalave_Center_OnTransition
	.byte 0

Sinnoh_Canalave_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_CANALAVE
	end

Sinnoh_Canalave_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Canalave_Center_EventScript_Guest::
	msgbox Sinnoh_Canalave_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_Center_EventScript_Guest_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

Sinnoh_Canalave_Center_EventScript_Guest2::
	msgbox Sinnoh_Canalave_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_Center_EventScript_Guest2_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

