Unova_Castelia_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Castelia_Center_OnTransition
	.byte 0

Unova_Castelia_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_CASTELIA
	end

Unova_Castelia_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Castelia_Center_EventScript_Guest::
	msgbox Unova_Castelia_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Castelia_Center_EventScript_Guest_Text::
	.string "Se a estrada estiver fechada, procure o\n"
	.string "GINÁSIO mais próximo. Sempre funciona.$"

Unova_Castelia_Center_EventScript_Guest2::
	msgbox Unova_Castelia_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Castelia_Center_EventScript_Guest2_Text::
	.string "Guarde uma POKé BALL boa para o dia em\n"
	.string "que uma lenda olhar para você.$"

