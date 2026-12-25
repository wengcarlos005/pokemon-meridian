Kalos_Coumarine_MapScripts::
	.byte 0

Kalos_Coumarine_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign1::
	msgbox Kalos_Coumarine_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign1_Text::
	.string "COUMARINE\p"
	.string "Porto embaixo, jardim em cima.$"

Kalos_Coumarine_EventScript_Sign2::
	msgbox Kalos_Coumarine_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign2_Text::
	.string "GINÁSIO DE COUMARINE\p"
	.string "LÍDER: RAMOS\p"
	.string "O jardineiro de folhas afiadas!$"

Kalos_Coumarine_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Kalos_Coumarine_EventScript_GateE_Open
	msgbox Kalos_Coumarine_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Coumarine_EventScript_GateE_Open::
	setflag FLAG_KALOS_GATE_ROTA13
	goto Regions_EventScript_GateOpens

Kalos_Coumarine_EventScript_GateE_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 4 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Kalos_Coumarine_EventScript_Npc1::
	msgbox Kalos_Coumarine_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Coumarine_EventScript_Npc1_Text::
	.string "O bondinho liga o porto ao morro. Eu vou\n"
	.string "a pé para economizar.$"

Kalos_Coumarine_EventScript_Npc2::
	msgbox Kalos_Coumarine_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Coumarine_EventScript_Npc2_Text::
	.string "O RAMOS conhece cada folha pelo nome.$"

Kalos_Coumarine_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GOGOAT, CRY_MODE_NORMAL
	msgbox Kalos_Coumarine_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Coumarine_EventScript_Pet1_Text::
	.string "Meeeh! (Leva você até a esquina.)$"

