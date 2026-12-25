Unova_Driftveil_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Driftveil_Center_OnTransition
	.byte 0

Unova_Driftveil_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_DRIFTVEIL
	end

Unova_Driftveil_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Driftveil_Center_EventScript_Guest::
	msgbox Unova_Driftveil_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Driftveil_Center_EventScript_Guest_Text::
	.string "Um amigo meu ganhou um filhote raro só\n"
	.string "por visitar todas as casas da cidade.$"

Unova_Driftveil_Center_EventScript_Guest2::
	msgbox Unova_Driftveil_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Driftveil_Center_EventScript_Guest2_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

