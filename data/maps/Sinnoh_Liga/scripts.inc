Sinnoh_Liga_MapScripts::
	.byte 0

Sinnoh_Liga_EventScript_Sign1::
	msgbox Sinnoh_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE SINNOH\p"
	.string "Oito INSÍGNIAS. Uma chance de cada vez.$"

Sinnoh_Liga_EventScript_Npc1::
	msgbox Sinnoh_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Liga_EventScript_Npc1_Text::
	.string "A CYNTHIA perdeu uma vez, há dez anos.\n"
	.string "Para o próprio irmãozinho.$"

Sinnoh_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GIBLE, CRY_MODE_NORMAL
	msgbox Sinnoh_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Liga_EventScript_Pet1_Text::
	.string "Gib! (Morde o seu sapato.)$"

