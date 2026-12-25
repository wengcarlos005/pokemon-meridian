Paldea_Montenevera_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Montenevera_Center_OnTransition
	.byte 0

Paldea_Montenevera_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_MONTENEVERA
	end

Paldea_Montenevera_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Montenevera_Center_EventScript_Guest::
	msgbox Paldea_Montenevera_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Montenevera_Center_EventScript_Guest_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

Paldea_Montenevera_Center_EventScript_Guest2::
	msgbox Paldea_Montenevera_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Montenevera_Center_EventScript_Guest2_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

