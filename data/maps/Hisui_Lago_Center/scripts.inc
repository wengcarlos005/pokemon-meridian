Hisui_Lago_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Lago_Center_OnTransition
	.byte 0

Hisui_Lago_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_LAGO
	end

Hisui_Lago_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Lago_Center_EventScript_Guest::
	msgbox Hisui_Lago_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Lago_Center_EventScript_Guest_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

Hisui_Lago_Center_EventScript_Guest2::
	msgbox Hisui_Lago_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Lago_Center_EventScript_Guest2_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

