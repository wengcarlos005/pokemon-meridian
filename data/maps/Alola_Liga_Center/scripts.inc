Alola_Liga_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Liga_Center_OnTransition
	.byte 0

Alola_Liga_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_LIGA
	end

Alola_Liga_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Liga_Center_EventScript_Guest::
	msgbox Alola_Liga_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Liga_Center_EventScript_Guest_Text::
	.string "Perdeu para um líder? Troque a ordem do\n"
	.string "time. Muda tudo!$"

Alola_Liga_Center_EventScript_Guest2::
	msgbox Alola_Liga_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Liga_Center_EventScript_Guest2_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

