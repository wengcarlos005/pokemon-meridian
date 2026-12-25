Paldea_Liga_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Liga_Center_OnTransition
	.byte 0

Paldea_Liga_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_LIGA
	end

Paldea_Liga_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Liga_Center_EventScript_Guest::
	msgbox Paldea_Liga_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Liga_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Paldea_Liga_Center_EventScript_Guest2::
	msgbox Paldea_Liga_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Liga_Center_EventScript_Guest2_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

