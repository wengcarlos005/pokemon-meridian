Unova_Undella_MapScripts::
	.byte 0

Unova_Undella_EventScript_Sign1::
	msgbox Unova_Undella_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Undella_EventScript_Sign1_Text::
	.string "UNDELLA\p"
	.string "Férias, mar e ruínas submersas.$"

Unova_Undella_EventScript_Npc1::
	msgbox Unova_Undella_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Undella_EventScript_Npc1_Text::
	.string "Debaixo da baía há um templo. Na parede\n"
	.string "está escrito: rei.$"

Unova_Undella_EventScript_Npc2::
	msgbox Unova_Undella_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Undella_EventScript_Npc2_Text::
	.string "A CYNTHIA de SINNOH passa o verão aqui.\n"
	.string "Ela treina mais que descansa!$"

Unova_Undella_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FRILLISH, CRY_MODE_NORMAL
	msgbox Unova_Undella_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Undella_EventScript_Pet1_Text::
	.string "Friii... (Todo cor-de-rosa.)$"

