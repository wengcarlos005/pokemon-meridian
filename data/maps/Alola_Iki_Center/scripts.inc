Alola_Iki_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Iki_Center_OnTransition
	.byte 0

Alola_Iki_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_IKI
	end

Alola_Iki_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Iki_Center_EventScript_Guest::
	msgbox Alola_Iki_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Iki_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Alola_Iki_Center_EventScript_Guest2::
	msgbox Alola_Iki_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Iki_Center_EventScript_Guest2_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

