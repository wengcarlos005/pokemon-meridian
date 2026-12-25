Kalos_Lumiose_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Lumiose_Center_OnTransition
	.byte 0

Kalos_Lumiose_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_LUMIOSE
	end

Kalos_Lumiose_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Lumiose_Center_EventScript_Guest::
	msgbox Kalos_Lumiose_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Lumiose_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Kalos_Lumiose_Center_EventScript_Guest2::
	msgbox Kalos_Lumiose_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Lumiose_Center_EventScript_Guest2_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

