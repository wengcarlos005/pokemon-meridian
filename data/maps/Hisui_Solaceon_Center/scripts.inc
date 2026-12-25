Hisui_Solaceon_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Solaceon_Center_OnTransition
	.byte 0

Hisui_Solaceon_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_SOLACEON
	end

Hisui_Solaceon_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Solaceon_Center_EventScript_Guest::
	msgbox Hisui_Solaceon_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Solaceon_Center_EventScript_Guest_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

Hisui_Solaceon_Center_EventScript_Guest2::
	msgbox Hisui_Solaceon_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Solaceon_Center_EventScript_Guest2_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

