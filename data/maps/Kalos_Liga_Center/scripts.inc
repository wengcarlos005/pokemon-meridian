Kalos_Liga_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Liga_Center_OnTransition
	.byte 0

Kalos_Liga_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_LIGA
	end

Kalos_Liga_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Liga_Center_EventScript_Guest::
	msgbox Kalos_Liga_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Liga_Center_EventScript_Guest_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

Kalos_Liga_Center_EventScript_Guest2::
	msgbox Kalos_Liga_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Liga_Center_EventScript_Guest2_Text::
	.string "O meu filho partiu com um POKéMON só.\n"
	.string "Voltou com seis e um diploma.$"

