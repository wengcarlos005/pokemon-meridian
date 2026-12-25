Galar_Circhester_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Circhester_Center_OnTransition
	.byte 0

Galar_Circhester_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_CIRCHESTER
	end

Galar_Circhester_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Circhester_Center_EventScript_Guest::
	msgbox Galar_Circhester_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Circhester_Center_EventScript_Guest_Text::
	.string "O vendedor de paletó, na loja, tem\n"
	.string "coisas que só existem nesta região.$"

Galar_Circhester_Center_EventScript_Guest2::
	msgbox Galar_Circhester_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Circhester_Center_EventScript_Guest2_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

