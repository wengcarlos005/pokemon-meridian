Galar_Postwick_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Postwick_Center_OnTransition
	.byte 0

Galar_Postwick_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_POSTWICK
	end

Galar_Postwick_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Postwick_Center_EventScript_Guest::
	msgbox Galar_Postwick_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Postwick_Center_EventScript_Guest_Text::
	.string "Cada INSÍGNIA abre uma estrada nova. É\n"
	.string "assim que a LIGA cuida de todos.$"

Galar_Postwick_Center_EventScript_Guest2::
	msgbox Galar_Postwick_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Postwick_Center_EventScript_Guest2_Text::
	.string "Líderes guardam o melhor POKéMON para\n"
	.string "o final. Guarde o seu também.$"

