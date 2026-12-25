Orange_Valencia_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Valencia_OnTransition
	.byte 0

Orange_Valencia_EventScript_Sign1::
	msgbox Orange_Valencia_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Valencia_EventScript_Sign1_Text::
	.string "ILHA VALENCIA\p"
	.string "Onde o sol pinta os POKéMON.$"

Orange_Valencia_OnTransition::
	setflag FLAG_ORANGE_STARTED
	setrespawn HEAL_LOCATION_ORANGE_VALENCIA
	end

Orange_Valencia_EventScript_Npc1::
	msgbox Orange_Valencia_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Valencia_EventScript_Npc1_Text::
	.string "Os VILEPLUME daqui têm bolinhas\n"
	.string "diferentes! A professora IVY anotou\l"
	.string "todas.$"

Orange_Valencia_EventScript_Npc2::
	msgbox Orange_Valencia_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Valencia_EventScript_Npc2_Text::
	.string "Deitado na areia, a gente ouve o navio\n"
	.string "chegar.$"

Orange_Valencia_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VILEPLUME, CRY_MODE_NORMAL
	msgbox Orange_Valencia_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Valencia_EventScript_Pet1_Text::
	.string "Vile! Viiile!$"

