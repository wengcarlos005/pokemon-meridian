Paldea_Cortondo_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Cortondo_Center_OnTransition
	.byte 0

Paldea_Cortondo_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_CORTONDO
	end

Paldea_Cortondo_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Cortondo_Center_EventScript_Guest::
	msgbox Paldea_Cortondo_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Cortondo_Center_EventScript_Guest_Text::
	.string "Tem um POKéMON que só gosta de quem\n"
	.string "fala baixinho com ele.$"

Paldea_Cortondo_Center_EventScript_Guest2::
	msgbox Paldea_Cortondo_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Cortondo_Center_EventScript_Guest2_Text::
	.string "Cada INSÍGNIA abre uma estrada nova. É\n"
	.string "assim que a LIGA cuida de todos.$"

