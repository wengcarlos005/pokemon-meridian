Kalos_Snowbelle_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Snowbelle_Center_OnTransition
	.byte 0

Kalos_Snowbelle_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_SNOWBELLE
	end

Kalos_Snowbelle_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Snowbelle_Center_EventScript_Guest::
	msgbox Kalos_Snowbelle_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Snowbelle_Center_EventScript_Guest_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

Kalos_Snowbelle_Center_EventScript_Guest2::
	msgbox Kalos_Snowbelle_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Snowbelle_Center_EventScript_Guest2_Text::
	.string "A MEGA EVOLUÇÃO pede uma pedra e muita\n"
	.string "confiança. Mais confiança que pedra.$"

