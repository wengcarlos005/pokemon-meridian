Unova_Liga_MapScripts::
	.byte 0

Unova_Liga_EventScript_Sign1::
	msgbox Unova_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE UNOVA\p"
	.string "Verdade ou ideais? Traga os dois.$"

Unova_Liga_EventScript_Npc1::
	msgbox Unova_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Liga_EventScript_Npc1_Text::
	.string "O ALDER cochila entre as lutas. Não se\n"
	.string "engane com o ronco.$"

Unova_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BRAVIARY, CRY_MODE_NORMAL
	msgbox Unova_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Liga_EventScript_Pet1_Text::
	.string "Braaa!$"

