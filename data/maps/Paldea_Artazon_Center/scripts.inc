Paldea_Artazon_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Artazon_Center_OnTransition
	.byte 0

Paldea_Artazon_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_ARTAZON
	end

Paldea_Artazon_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Artazon_Center_EventScript_Guest::
	msgbox Paldea_Artazon_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Artazon_Center_EventScript_Guest_Text::
	.string "O meu filho partiu com um POKéMON só.\n"
	.string "Voltou com seis e um diploma.$"

Paldea_Artazon_Center_EventScript_Guest2::
	msgbox Paldea_Artazon_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Artazon_Center_EventScript_Guest2_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

