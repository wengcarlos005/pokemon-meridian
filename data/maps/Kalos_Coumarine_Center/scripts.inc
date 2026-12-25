Kalos_Coumarine_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Coumarine_Center_OnTransition
	.byte 0

Kalos_Coumarine_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_COUMARINE
	end

Kalos_Coumarine_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Coumarine_Center_EventScript_Guest::
	msgbox Kalos_Coumarine_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Coumarine_Center_EventScript_Guest_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

Kalos_Coumarine_Center_EventScript_Guest2::
	msgbox Kalos_Coumarine_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Coumarine_Center_EventScript_Guest2_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

