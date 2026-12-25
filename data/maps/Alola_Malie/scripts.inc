Alola_Malie_MapScripts::
	.byte 0

Alola_Malie_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign1::
	msgbox Alola_Malie_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign1_Text::
	.string "MALIE\p"
	.string "Jardins de JOHTO no meio do mar.$"

Alola_Malie_EventScript_Sign2::
	msgbox Alola_Malie_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign2_Text::
	.string "PROVA DO OBSERVATÓRIO\p"
	.string "CAPITÃO: SOPHOCLES\p"
	.string "Gênio com medo do escuro!$"

Alola_Malie_EventScript_GateS::
	msgbox Alola_Malie_EventScript_GateS_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_GateS_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 5 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Alola_Malie_EventScript_GateN::
	msgbox Alola_Malie_EventScript_GateN_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_GateN_Text::
	.string "SKULL: Yo, yo, yo! A rua é nossa, volta\n"
	.string "pra casa, YO! (O chefe tá em PO.)$"

Alola_Malie_EventScript_Npc1::
	msgbox Alola_Malie_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_Npc1_Text::
	.string "Os meus avós vieram de JOHTO e fizeram\n"
	.string "este jardim de saudade.$"

Alola_Malie_EventScript_Npc2::
	msgbox Alola_Malie_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_Npc2_Text::
	.string "A biblioteca tem um livro que fala de\n"
	.string "uma criança das estrelas.$"

Alola_Malie_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TOGEDEMARU, CRY_MODE_NORMAL
	msgbox Alola_Malie_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Malie_EventScript_Pet1_Text::
	.string "Marumaru! (Espeta quando ri.)$"

