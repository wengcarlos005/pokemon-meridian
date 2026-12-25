Sinnoh_Oreburgh_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Oreburgh_Center_OnTransition
	.byte 0

Sinnoh_Oreburgh_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_OREBURGH
	end

Sinnoh_Oreburgh_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Oreburgh_Center_EventScript_Guest::
	msgbox Sinnoh_Oreburgh_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Oreburgh_Center_EventScript_Guest_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

Sinnoh_Oreburgh_Center_EventScript_Guest2::
	msgbox Sinnoh_Oreburgh_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Oreburgh_Center_EventScript_Guest2_Text::
	.string "Um amigo meu ganhou um filhote raro só\n"
	.string "por visitar todas as casas da cidade.$"

