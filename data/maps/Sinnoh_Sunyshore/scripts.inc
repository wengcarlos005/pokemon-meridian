Sinnoh_Sunyshore_MapScripts::
	.byte 0

Sinnoh_Sunyshore_EventScript_Sign1::
	msgbox Sinnoh_Sunyshore_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Sunyshore_EventScript_Sign1_Text::
	.string "SUNYSHORE\p"
	.string "Cidade de energia solar.$"

Sinnoh_Sunyshore_EventScript_Sign2::
	msgbox Sinnoh_Sunyshore_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Sunyshore_EventScript_Sign2_Text::
	.string "GINÁSIO DE SUNYSHORE\p"
	.string "LÍDER: VOLKNER\p"
	.string "A estrela brilhante que ilumina a\n"
	.string "cidade!$"

Sinnoh_Sunyshore_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Sinnoh_Sunyshore_EventScript_GateN_Open
	msgbox Sinnoh_Sunyshore_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Sunyshore_EventScript_GateN_Open::
	setflag FLAG_SINNOH_GATE_ROTA223
	goto Regions_EventScript_GateOpens

Sinnoh_Sunyshore_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 8 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Sinnoh_Sunyshore_EventScript_Npc1::
	msgbox Sinnoh_Sunyshore_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Sunyshore_EventScript_Npc1_Text::
	.string "As calçadas são painéis solares. Quando\n"
	.string "o VOLKNER se empolga, a luz cai.$"

Sinnoh_Sunyshore_EventScript_Npc2::
	msgbox Sinnoh_Sunyshore_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Sunyshore_EventScript_Npc2_Text::
	.string "Do outro lado do mar fica a LIGA. Só os\n"
	.string "fortes atravessam.$"

Sinnoh_Sunyshore_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ELECTIVIRE, CRY_MODE_NORMAL
	msgbox Sinnoh_Sunyshore_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Sunyshore_EventScript_Pet1_Text::
	.string "Bzzz-vire!$"

