Sinnoh_Liga_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Liga_Center_OnTransition
	.byte 0

Sinnoh_Liga_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_LIGA
	end

Sinnoh_Liga_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Liga_Center_EventScript_Guest::
	msgbox Sinnoh_Liga_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Liga_Center_EventScript_Guest_Text::
	.string "Já viu um brilho no matinho? São raros,\n"
	.string "mas aparecem mais do que antigamente.$"

Sinnoh_Liga_Center_EventScript_Guest2::
	msgbox Sinnoh_Liga_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Liga_Center_EventScript_Guest2_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

