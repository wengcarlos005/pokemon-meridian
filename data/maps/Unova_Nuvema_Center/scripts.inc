Unova_Nuvema_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nuvema_Center_OnTransition
	.byte 0

Unova_Nuvema_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_NUVEMA
	end

Unova_Nuvema_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Nuvema_Center_EventScript_Guest::
	msgbox Unova_Nuvema_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Nuvema_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Unova_Nuvema_Center_EventScript_Guest2::
	msgbox Unova_Nuvema_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Nuvema_Center_EventScript_Guest2_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

