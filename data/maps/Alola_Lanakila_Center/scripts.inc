Alola_Lanakila_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Lanakila_Center_OnTransition
	.byte 0

Alola_Lanakila_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_LANAKILA
	end

Alola_Lanakila_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Lanakila_Center_EventScript_Guest::
	msgbox Alola_Lanakila_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Lanakila_Center_EventScript_Guest_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

Alola_Lanakila_Center_EventScript_Guest2::
	msgbox Alola_Lanakila_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Lanakila_Center_EventScript_Guest2_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

