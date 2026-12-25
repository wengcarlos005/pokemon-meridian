Hisui_Templo_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Templo_Center_OnTransition
	.byte 0

Hisui_Templo_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_TEMPLO
	end

Hisui_Templo_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Templo_Center_EventScript_Guest::
	msgbox Hisui_Templo_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Templo_Center_EventScript_Guest_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

Hisui_Templo_Center_EventScript_Guest2::
	msgbox Hisui_Templo_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Templo_Center_EventScript_Guest2_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

