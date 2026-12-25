Paldea_Cortondo_MapScripts::
	.byte 0

Paldea_Cortondo_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Paldea_Cortondo_EventScript_Sign1::
	msgbox Paldea_Cortondo_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Cortondo_EventScript_Sign1_Text::
	.string "CORTONDO\p"
	.string "Doce até no nome.$"

Paldea_Cortondo_EventScript_Sign2::
	msgbox Paldea_Cortondo_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Cortondo_EventScript_Sign2_Text::
	.string "GINÁSIO DE CORTONDO\p"
	.string "LÍDER: KATY\p"
	.string "A confeiteira das teias de açúcar!$"

Paldea_Cortondo_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Paldea_Cortondo_EventScript_GateN_Open
	msgbox Paldea_Cortondo_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cortondo_EventScript_GateN_Open::
	setflag FLAG_PALDEA_GATE_OESTE1
	goto Regions_EventScript_GateOpens

Paldea_Cortondo_EventScript_GateN_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 3 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Paldea_Cortondo_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Paldea_Cortondo_EventScript_GateS_Open
	msgbox Paldea_Cortondo_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cortondo_EventScript_GateS_Open::
	setflag FLAG_PALDEA_GATE_SUL6
	goto Regions_EventScript_GateOpens

Paldea_Cortondo_EventScript_GateS_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 6 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Paldea_Cortondo_EventScript_Npc1::
	msgbox Paldea_Cortondo_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Cortondo_EventScript_Npc1_Text::
	.string "O desafio é rolar uma azeitona gigante.\n"
	.string "Eu rolei junto.$"

Paldea_Cortondo_EventScript_Npc2::
	msgbox Paldea_Cortondo_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Cortondo_EventScript_Npc2_Text::
	.string "Azeite no pão. Pronto, filosofia.$"

Paldea_Cortondo_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SMOLIV, CRY_MODE_NORMAL
	msgbox Paldea_Cortondo_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Cortondo_EventScript_Pet1_Text::
	.string "Smo... (Esconde o rostinho.)$"

