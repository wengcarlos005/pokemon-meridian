Hisui_Jubileu_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Jubileu_Center_OnTransition
	.byte 0

Hisui_Jubileu_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_JUBILEU
	end

Hisui_Jubileu_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Jubileu_Center_EventScript_Guest::
	msgbox Hisui_Jubileu_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Jubileu_Center_EventScript_Guest_Text::
	.string "Dizem que cada região treme um\n"
	.string "pouquinho quando um CAMPEÃO chega.$"

Hisui_Jubileu_Center_EventScript_Guest2::
	msgbox Hisui_Jubileu_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Jubileu_Center_EventScript_Guest2_Text::
	.string "Já viu um brilho no matinho? São raros,\n"
	.string "mas aparecem mais do que antigamente.$"

