Sinnoh_Sandgem_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Sandgem_Center_OnTransition
	.byte 0

Sinnoh_Sandgem_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_SANDGEM
	end

Sinnoh_Sandgem_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Sandgem_Center_EventScript_Guest::
	msgbox Sinnoh_Sandgem_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Sandgem_Center_EventScript_Guest_Text::
	.string "Segure B para andar devagar. O jogo já\n"
	.string "corre por você!$"

Sinnoh_Sandgem_Center_EventScript_Guest2::
	msgbox Sinnoh_Sandgem_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Sandgem_Center_EventScript_Guest2_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

