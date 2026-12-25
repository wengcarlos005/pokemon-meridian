Galar_Spikemuth_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Spikemuth_Center_OnTransition
	.byte 0

Galar_Spikemuth_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_SPIKEMUTH
	end

Galar_Spikemuth_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Spikemuth_Center_EventScript_Guest::
	msgbox Galar_Spikemuth_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Spikemuth_Center_EventScript_Guest_Text::
	.string "Um amigo meu ganhou um filhote raro só\n"
	.string "por visitar todas as casas da cidade.$"

Galar_Spikemuth_Center_EventScript_Guest2::
	msgbox Galar_Spikemuth_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Spikemuth_Center_EventScript_Guest2_Text::
	.string "Os mais velhos dizem que os MERIDIANOS\n"
	.string "ligam todas as regiões por baixo do mar.$"

