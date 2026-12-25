Unova_Opelucid_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Opelucid_Center_OnTransition
	.byte 0

Unova_Opelucid_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_OPELUCID
	end

Unova_Opelucid_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Opelucid_Center_EventScript_Guest::
	msgbox Unova_Opelucid_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Opelucid_Center_EventScript_Guest_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

Unova_Opelucid_Center_EventScript_Guest2::
	msgbox Unova_Opelucid_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Opelucid_Center_EventScript_Guest2_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

