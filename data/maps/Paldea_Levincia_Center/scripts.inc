Paldea_Levincia_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Levincia_Center_OnTransition
	.byte 0

Paldea_Levincia_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_LEVINCIA
	end

Paldea_Levincia_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Levincia_Center_EventScript_Guest::
	msgbox Paldea_Levincia_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Levincia_Center_EventScript_Guest_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

Paldea_Levincia_Center_EventScript_Guest2::
	msgbox Paldea_Levincia_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Levincia_Center_EventScript_Guest2_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

