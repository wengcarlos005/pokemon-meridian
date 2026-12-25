Paldea_Artazon_MapScripts::
	.byte 0

Paldea_Artazon_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Paldea_Artazon_EventScript_Sign1::
	msgbox Paldea_Artazon_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Artazon_EventScript_Sign1_Text::
	.string "ARTAZON\p"
	.string "Um museu sem teto.$"

Paldea_Artazon_EventScript_Sign2::
	msgbox Paldea_Artazon_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Artazon_EventScript_Sign2_Text::
	.string "GINÁSIO DE ARTAZON\p"
	.string "LÍDER: BRASSIUS\p"
	.string "O verdugo da arte!$"

Paldea_Artazon_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Paldea_Artazon_EventScript_GateN_Open
	msgbox Paldea_Artazon_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Artazon_EventScript_GateN_Open::
	setflag FLAG_PALDEA_GATE_LESTE1
	goto Regions_EventScript_GateOpens

Paldea_Artazon_EventScript_GateN_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 2 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Paldea_Artazon_EventScript_Npc1::
	msgbox Paldea_Artazon_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Artazon_EventScript_Npc1_Text::
	.string "Aquilo é escultura ou SUNFLORA? Aqui\n"
	.string "nunca se sabe.$"

Paldea_Artazon_EventScript_Npc2::
	msgbox Paldea_Artazon_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Artazon_EventScript_Npc2_Text::
	.string "O moinho gira ao contrário quando o\n"
	.string "BRASSIUS está triste.$"

Paldea_Artazon_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SUNFLORA, CRY_MODE_NORMAL
	msgbox Paldea_Artazon_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Artazon_EventScript_Pet1_Text::
	.string "Sun! Sun! (Fica parada feito estátua.)$"

