Alola_Malie_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Malie_Center_OnTransition
	.byte 0

Alola_Malie_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_MALIE
	end

Alola_Malie_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Malie_Center_EventScript_Guest::
	msgbox Alola_Malie_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Malie_Center_EventScript_Guest_Text::
	.string "Se a estrada estiver fechada, procure o\n"
	.string "GINÁSIO mais próximo. Sempre funciona.$"

Alola_Malie_Center_EventScript_Guest2::
	msgbox Alola_Malie_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Malie_Center_EventScript_Guest2_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

