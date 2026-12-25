Paldea_Alfornada_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Alfornada_Center_OnTransition
	.byte 0

Paldea_Alfornada_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_ALFORNADA
	end

Paldea_Alfornada_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Alfornada_Center_EventScript_Guest::
	msgbox Paldea_Alfornada_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Alfornada_Center_EventScript_Guest_Text::
	.string "Eu troquei um POKéMON com um\n"
	.string "marinheiro. Ele jurou que vinha das\l"
	.string "ILHAS LARANJA!$"

Paldea_Alfornada_Center_EventScript_Guest2::
	msgbox Paldea_Alfornada_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Alfornada_Center_EventScript_Guest2_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

