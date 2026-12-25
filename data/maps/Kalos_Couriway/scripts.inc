Kalos_Couriway_MapScripts::
	.byte 0

Kalos_Couriway_EventScript_Sign1::
	msgbox Kalos_Couriway_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Couriway_EventScript_Sign1_Text::
	.string "COURIWAY\p"
	.string "Cachoeiras e saudade.$"

Kalos_Couriway_EventScript_Npc1::
	msgbox Kalos_Couriway_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Couriway_EventScript_Npc1_Text::
	.string "Aqui o rio cai três vezes. Eu caí quatro.$"

Kalos_Couriway_EventScript_Npc2::
	msgbox Kalos_Couriway_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Couriway_EventScript_Npc2_Text::
	.string "Um homem de três metros de altura\n"
	.string "passou por aqui, procurando uma\l"
	.string "FLOETTE.$"

Kalos_Couriway_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GOODRA, CRY_MODE_NORMAL
	msgbox Kalos_Couriway_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Couriway_EventScript_Pet1_Text::
	.string "Guuu! (Abraço pegajoso.)$"

