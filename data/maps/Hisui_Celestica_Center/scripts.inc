Hisui_Celestica_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Celestica_Center_OnTransition
	.byte 0

Hisui_Celestica_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_CELESTICA
	end

Hisui_Celestica_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Celestica_Center_EventScript_Guest::
	msgbox Hisui_Celestica_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Celestica_Center_EventScript_Guest_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

Hisui_Celestica_Center_EventScript_Guest2::
	msgbox Hisui_Celestica_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Celestica_Center_EventScript_Guest2_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

