Hisui_Neve_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Neve_Center_OnTransition
	.byte 0

Hisui_Neve_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_NEVE
	end

Hisui_Neve_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Neve_Center_EventScript_Guest::
	msgbox Hisui_Neve_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Neve_Center_EventScript_Guest_Text::
	.string "Tem um POKéMON que só gosta de quem\n"
	.string "fala baixinho com ele.$"

Hisui_Neve_Center_EventScript_Guest2::
	msgbox Hisui_Neve_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Neve_Center_EventScript_Guest2_Text::
	.string "A MEGA EVOLUÇÃO pede uma pedra e muita\n"
	.string "confiança. Mais confiança que pedra.$"

