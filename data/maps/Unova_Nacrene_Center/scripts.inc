Unova_Nacrene_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nacrene_Center_OnTransition
	.byte 0

Unova_Nacrene_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_NACRENE
	end

Unova_Nacrene_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Nacrene_Center_EventScript_Guest::
	msgbox Unova_Nacrene_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Nacrene_Center_EventScript_Guest_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

Unova_Nacrene_Center_EventScript_Guest2::
	msgbox Unova_Nacrene_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Nacrene_Center_EventScript_Guest2_Text::
	.string "Eu troquei um POKéMON com um\n"
	.string "marinheiro. Ele jurou que vinha das\l"
	.string "ILHAS LARANJA!$"

