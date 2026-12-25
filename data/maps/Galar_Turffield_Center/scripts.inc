Galar_Turffield_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Turffield_Center_OnTransition
	.byte 0

Galar_Turffield_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_TURFFIELD
	end

Galar_Turffield_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Turffield_Center_EventScript_Guest::
	msgbox Galar_Turffield_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Turffield_Center_EventScript_Guest_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

Galar_Turffield_Center_EventScript_Guest2::
	msgbox Galar_Turffield_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Turffield_Center_EventScript_Guest2_Text::
	.string "A MEGA EVOLUÇÃO pede uma pedra e muita\n"
	.string "confiança. Mais confiança que pedra.$"

