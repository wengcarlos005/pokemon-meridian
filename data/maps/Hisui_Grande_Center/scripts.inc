Hisui_Grande_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Grande_Center_OnTransition
	.byte 0

Hisui_Grande_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_GRANDE
	end

Hisui_Grande_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Grande_Center_EventScript_Guest::
	msgbox Hisui_Grande_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Grande_Center_EventScript_Guest_Text::
	.string "Na MOCHILA, os TM nunca acabam. Pode\n"
	.string "ensinar o mesmo golpe para o time\l"
	.string "inteiro!$"

Hisui_Grande_Center_EventScript_Guest2::
	msgbox Hisui_Grande_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Grande_Center_EventScript_Guest2_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

