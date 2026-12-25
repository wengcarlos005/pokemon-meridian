Unova_Liga_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Liga_Center_OnTransition
	.byte 0

Unova_Liga_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_LIGA
	end

Unova_Liga_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Liga_Center_EventScript_Guest::
	msgbox Unova_Liga_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Liga_Center_EventScript_Guest_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

Unova_Liga_Center_EventScript_Guest2::
	msgbox Unova_Liga_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Liga_Center_EventScript_Guest2_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

