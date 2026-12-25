Paldea_Mesagoza_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Mesagoza_Center_OnTransition
	.byte 0

Paldea_Mesagoza_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_MESAGOZA
	end

Paldea_Mesagoza_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Mesagoza_Center_EventScript_Guest::
	msgbox Paldea_Mesagoza_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_Center_EventScript_Guest_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

Paldea_Mesagoza_Center_EventScript_Guest2::
	msgbox Paldea_Mesagoza_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_Center_EventScript_Guest2_Text::
	.string "Segure B para andar devagar. O jogo já\n"
	.string "corre por você!$"

