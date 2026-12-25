Kalos_Liga_MapScripts::
	.byte 0

Kalos_Liga_EventScript_Sign1::
	msgbox Kalos_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE KALOS\p"
	.string "Quatro salões e uma estrela.$"

Kalos_Liga_EventScript_Npc1::
	msgbox Kalos_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Liga_EventScript_Npc1_Text::
	.string "Tenho um autógrafo da DIANTHA. Ela\n"
	.string "assina no gesso também!$"

Kalos_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FLORGES, CRY_MODE_NORMAL
	msgbox Kalos_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Liga_EventScript_Pet1_Text::
	.string "Floor... (Perfume de jardim real.)$"

