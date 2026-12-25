Sinnoh_Veilstone_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Veilstone_Center_OnTransition
	.byte 0

Sinnoh_Veilstone_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_VEILSTONE
	end

Sinnoh_Veilstone_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Veilstone_Center_EventScript_Guest::
	msgbox Sinnoh_Veilstone_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_Center_EventScript_Guest_Text::
	.string "Se achar um caminho com degraus,\n"
	.string "lembre: descer é fácil, subir nem tanto.$"

Sinnoh_Veilstone_Center_EventScript_Guest2::
	msgbox Sinnoh_Veilstone_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_Center_EventScript_Guest2_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

