Paldea_Liga_MapScripts::
	.byte 0

Paldea_Liga_EventScript_Sign1::
	msgbox Paldea_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE PALDEA\p"
	.string "Primeiro a entrevista. Depois a batalha.$"

Paldea_Liga_EventScript_Npc1::
	msgbox Paldea_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Liga_EventScript_Npc1_Text::
	.string "Na entrevista eu disse que a minha cor\n"
	.string "favorita era TERÇA.$"

Paldea_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KINGAMBIT, CRY_MODE_NORMAL
	msgbox Paldea_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Liga_EventScript_Pet1_Text::
	.string "Gam. (Senta-se feito general.)$"

