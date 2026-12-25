Alola_Seafolk_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Seafolk_Center_OnTransition
	.byte 0

Alola_Seafolk_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_SEAFOLK
	end

Alola_Seafolk_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Seafolk_Center_EventScript_Guest::
	msgbox Alola_Seafolk_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Seafolk_Center_EventScript_Guest_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

Alola_Seafolk_Center_EventScript_Guest2::
	msgbox Alola_Seafolk_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Seafolk_Center_EventScript_Guest2_Text::
	.string "Já viu um brilho no matinho? São raros,\n"
	.string "mas aparecem mais do que antigamente.$"

