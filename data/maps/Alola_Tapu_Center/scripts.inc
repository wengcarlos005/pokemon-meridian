Alola_Tapu_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Tapu_Center_OnTransition
	.byte 0

Alola_Tapu_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_TAPU
	end

Alola_Tapu_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Tapu_Center_EventScript_Guest::
	msgbox Alola_Tapu_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Tapu_Center_EventScript_Guest_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

Alola_Tapu_Center_EventScript_Guest2::
	msgbox Alola_Tapu_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Tapu_Center_EventScript_Guest2_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

