Unova_Nimbasa_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nimbasa_Center_OnTransition
	.byte 0

Unova_Nimbasa_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_NIMBASA
	end

Unova_Nimbasa_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Nimbasa_Center_EventScript_Guest::
	msgbox Unova_Nimbasa_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Nimbasa_Center_EventScript_Guest_Text::
	.string "Já viu um brilho no matinho? São raros,\n"
	.string "mas aparecem mais do que antigamente.$"

Unova_Nimbasa_Center_EventScript_Guest2::
	msgbox Unova_Nimbasa_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Nimbasa_Center_EventScript_Guest2_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

