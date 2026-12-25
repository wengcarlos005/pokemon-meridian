Galar_Ballonlea_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Ballonlea_Center_OnTransition
	.byte 0

Galar_Ballonlea_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_BALLONLEA
	end

Galar_Ballonlea_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Ballonlea_Center_EventScript_Guest::
	msgbox Galar_Ballonlea_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Ballonlea_Center_EventScript_Guest_Text::
	.string "Se a estrada estiver fechada, procure o\n"
	.string "GINÁSIO mais próximo. Sempre funciona.$"

Galar_Ballonlea_Center_EventScript_Guest2::
	msgbox Galar_Ballonlea_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Ballonlea_Center_EventScript_Guest2_Text::
	.string "De noite a cidade fica linda. Olhe só as\n"
	.string "janelas acesas!$"

