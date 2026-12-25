Alola_Liga_MapScripts::
	.byte 0

Alola_Liga_EventScript_Sign1::
	msgbox Alola_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE ALOLA\p"
	.string "Tinta fresca!$"

Alola_Liga_EventScript_Npc1::
	msgbox Alola_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Liga_EventScript_Npc1_Text::
	.string "O KUKUI ajudou a carregar as pedras.\n"
	.string "Sem camisa, na neve.$"

Alola_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KOMMO_O, CRY_MODE_NORMAL
	msgbox Alola_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Liga_EventScript_Pet1_Text::
	.string "Kommo! (Escamas tilintam.)$"

