Galar_Motostoke_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Motostoke_Center_OnTransition
	.byte 0

Galar_Motostoke_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_MOTOSTOKE
	end

Galar_Motostoke_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Motostoke_Center_EventScript_Guest::
	msgbox Galar_Motostoke_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Motostoke_Center_EventScript_Guest_Text::
	.string "O CENTRO POKéMON é de graça no mundo\n"
	.string "inteiro. Isso não é lindo?$"

Galar_Motostoke_Center_EventScript_Guest2::
	msgbox Galar_Motostoke_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Motostoke_Center_EventScript_Guest2_Text::
	.string "O meu filho partiu com um POKéMON só.\n"
	.string "Voltou com seis e um diploma.$"

