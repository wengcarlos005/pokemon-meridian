Paldea_Medali_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Medali_Center_OnTransition
	.byte 0

Paldea_Medali_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_MEDALI
	end

Paldea_Medali_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Medali_Center_EventScript_Guest::
	msgbox Paldea_Medali_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Medali_Center_EventScript_Guest_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

Paldea_Medali_Center_EventScript_Guest2::
	msgbox Paldea_Medali_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Medali_Center_EventScript_Guest2_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

