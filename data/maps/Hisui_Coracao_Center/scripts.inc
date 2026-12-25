Hisui_Coracao_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Coracao_Center_OnTransition
	.byte 0

Hisui_Coracao_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_CORACAO
	end

Hisui_Coracao_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Coracao_Center_EventScript_Guest::
	msgbox Hisui_Coracao_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Coracao_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Hisui_Coracao_Center_EventScript_Guest2::
	msgbox Hisui_Coracao_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Coracao_Center_EventScript_Guest2_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

