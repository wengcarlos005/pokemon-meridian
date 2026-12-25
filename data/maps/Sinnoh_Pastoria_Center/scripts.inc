Sinnoh_Pastoria_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Pastoria_Center_OnTransition
	.byte 0

Sinnoh_Pastoria_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_PASTORIA
	end

Sinnoh_Pastoria_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Pastoria_Center_EventScript_Guest::
	msgbox Sinnoh_Pastoria_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_Center_EventScript_Guest_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

Sinnoh_Pastoria_Center_EventScript_Guest2::
	msgbox Sinnoh_Pastoria_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_Center_EventScript_Guest2_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

