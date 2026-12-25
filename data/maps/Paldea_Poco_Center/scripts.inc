Paldea_Poco_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Poco_Center_OnTransition
	.byte 0

Paldea_Poco_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_POCO
	end

Paldea_Poco_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Poco_Center_EventScript_Guest::
	msgbox Paldea_Poco_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Poco_Center_EventScript_Guest_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

Paldea_Poco_Center_EventScript_Guest2::
	msgbox Paldea_Poco_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Poco_Center_EventScript_Guest2_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

