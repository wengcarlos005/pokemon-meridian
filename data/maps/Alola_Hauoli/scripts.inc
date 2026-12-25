Alola_Hauoli_MapScripts::
	.byte 0

Alola_Hauoli_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Hauoli_EventScript_Sign1::
	msgbox Alola_Hauoli_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Hauoli_EventScript_Sign1_Text::
	.string "HAU OLI\p"
	.string "Praia, compras e MALASADAS.$"

Alola_Hauoli_EventScript_Sign2::
	msgbox Alola_Hauoli_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Hauoli_EventScript_Sign2_Text::
	.string "PROVA DE MELEMELE\p"
	.string "CAPITÃO: ILIMA\p"
	.string "Pureza e elegância!$"

Alola_Hauoli_EventScript_GateE::
	msgbox Alola_Hauoli_EventScript_GateE_Text, MSGBOX_NPC
	end

Alola_Hauoli_EventScript_GateE_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 1 INSÍGNIA sabe o que faz. Os\n"
	.string "outros esperam.$"

Alola_Hauoli_EventScript_Npc1::
	msgbox Alola_Hauoli_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Hauoli_EventScript_Npc1_Text::
	.string "O mar daqui é morno até de noite.$"

Alola_Hauoli_EventScript_Npc2::
	msgbox Alola_Hauoli_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Hauoli_EventScript_Npc2_Text::
	.string "O EXEGGUTOR não cabe na foto! Nunca\n"
	.string "cabe!$"

Alola_Hauoli_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox Alola_Hauoli_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Hauoli_EventScript_Pet1_Text::
	.string "Pika! (Usa um colar de flores.)$"

