Paldea_Cascarrafa_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Cascarrafa_Center_OnTransition
	.byte 0

Paldea_Cascarrafa_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_CASCARRAFA
	end

Paldea_Cascarrafa_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Cascarrafa_Center_EventScript_Guest::
	msgbox Paldea_Cascarrafa_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Cascarrafa_Center_EventScript_Guest_Text::
	.string "Se a estrada estiver fechada, procure o\n"
	.string "GINÁSIO mais próximo. Sempre funciona.$"

Paldea_Cascarrafa_Center_EventScript_Guest2::
	msgbox Paldea_Cascarrafa_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Cascarrafa_Center_EventScript_Guest2_Text::
	.string "Já viu um brilho no matinho? São raros,\n"
	.string "mas aparecem mais do que antigamente.$"

