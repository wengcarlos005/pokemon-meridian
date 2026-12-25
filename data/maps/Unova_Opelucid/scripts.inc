Unova_Opelucid_MapScripts::
	.byte 0

Unova_Opelucid_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Opelucid_EventScript_Sign1::
	msgbox Unova_Opelucid_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Opelucid_EventScript_Sign1_Text::
	.string "OPELUCID\p"
	.string "Tradição e futuro na mesma rua.$"

Unova_Opelucid_EventScript_Sign2::
	msgbox Unova_Opelucid_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Opelucid_EventScript_Sign2_Text::
	.string "GINÁSIO DE OPELUCID\p"
	.string "LÍDER: DRAYDEN\p"
	.string "Senhor dos dragões, prefeito da cidade!$"

Unova_Opelucid_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Unova_Opelucid_EventScript_GateN_Open
	msgbox Unova_Opelucid_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Unova_Opelucid_EventScript_GateN_Open::
	setflag FLAG_UNOVA_GATE_ROTA10
	goto Regions_EventScript_GateOpens

Unova_Opelucid_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 8 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Unova_Opelucid_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 7, Unova_Opelucid_EventScript_GateS_Open
	msgbox Unova_Opelucid_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Unova_Opelucid_EventScript_GateS_Open::
	setflag FLAG_UNOVA_GATE_ROTA9
	goto Regions_EventScript_GateOpens

Unova_Opelucid_EventScript_GateS_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 7 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Unova_Opelucid_EventScript_Npc1::
	msgbox Unova_Opelucid_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Opelucid_EventScript_Npc1_Text::
	.string "Prefeito de manhã, LÍDER de tarde,\n"
	.string "barba impecável o dia inteiro.$"

Unova_Opelucid_EventScript_Npc2::
	msgbox Unova_Opelucid_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Opelucid_EventScript_Npc2_Text::
	.string "A IRIS balança nas árvores do parque. O\n"
	.string "prefeito finge que não vê.$"

Unova_Opelucid_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AXEW, CRY_MODE_NORMAL
	msgbox Unova_Opelucid_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Opelucid_EventScript_Pet1_Text::
	.string "Axew! (Afia a presa na placa.)$"

