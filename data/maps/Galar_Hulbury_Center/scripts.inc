Galar_Hulbury_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Hulbury_Center_OnTransition
	.byte 0

Galar_Hulbury_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_HULBURY
	end

Galar_Hulbury_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Hulbury_Center_EventScript_Guest::
	msgbox Galar_Hulbury_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Hulbury_Center_EventScript_Guest_Text::
	.string "Eu troquei um POKéMON com um\n"
	.string "marinheiro. Ele jurou que vinha das\l"
	.string "ILHAS LARANJA!$"

Galar_Hulbury_Center_EventScript_Guest2::
	msgbox Galar_Hulbury_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Hulbury_Center_EventScript_Guest2_Text::
	.string "Segure B para andar devagar. O jogo já\n"
	.string "corre por você!$"

