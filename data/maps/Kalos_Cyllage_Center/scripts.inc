Kalos_Cyllage_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Cyllage_Center_OnTransition
	.byte 0

Kalos_Cyllage_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_CYLLAGE
	end

Kalos_Cyllage_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Cyllage_Center_EventScript_Guest::
	msgbox Kalos_Cyllage_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Cyllage_Center_EventScript_Guest_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

Kalos_Cyllage_Center_EventScript_Guest2::
	msgbox Kalos_Cyllage_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Cyllage_Center_EventScript_Guest2_Text::
	.string "Um amigo meu ganhou um filhote raro só\n"
	.string "por visitar todas as casas da cidade.$"

