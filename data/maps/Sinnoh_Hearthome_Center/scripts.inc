Sinnoh_Hearthome_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Hearthome_Center_OnTransition
	.byte 0

Sinnoh_Hearthome_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_HEARTHOME
	end

Sinnoh_Hearthome_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Hearthome_Center_EventScript_Guest::
	msgbox Sinnoh_Hearthome_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Hearthome_Center_EventScript_Guest_Text::
	.string "O meu filho partiu com um POKéMON só.\n"
	.string "Voltou com seis e um diploma.$"

Sinnoh_Hearthome_Center_EventScript_Guest2::
	msgbox Sinnoh_Hearthome_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Hearthome_Center_EventScript_Guest2_Text::
	.string "Na MOCHILA, os TM nunca acabam. Pode\n"
	.string "ensinar o mesmo golpe para o time\l"
	.string "inteiro!$"

