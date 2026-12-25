Alola_Tapu_MapScripts::
	.byte 0

Alola_Tapu_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Tapu_EventScript_Sign1::
	msgbox Alola_Tapu_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Tapu_EventScript_Sign1_Text::
	.string "TAPU\p"
	.string "O que a onda levou, o vento conta.$"

Alola_Tapu_EventScript_Sign2::
	msgbox Alola_Tapu_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Tapu_EventScript_Sign2_Text::
	.string "PROVA DO MERCADO VAZIO\p"
	.string "CAPITÃ: ACEROLA\p"
	.string "Princesa dos fantasmas!$"

Alola_Tapu_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Alola_Tapu_EventScript_GateE_Open
	msgbox Alola_Tapu_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Alola_Tapu_EventScript_GateE_Open::
	setflag FLAG_ALOLA_GATE_ROTA17
	goto Regions_EventScript_GateOpens

Alola_Tapu_EventScript_GateE_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 6 INSÍGNIAs.$"

Alola_Tapu_EventScript_Npc1::
	msgbox Alola_Tapu_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Tapu_EventScript_Npc1_Text::
	.string "O TAPU BULU destruiu o supermercado.\n"
	.string "Ninguém pediu desculpas. Nem nós, nem\l"
	.string "ele.$"

Alola_Tapu_EventScript_Npc2::
	msgbox Alola_Tapu_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Tapu_EventScript_Npc2_Text::
	.string "Tem um PIKACHU ali dentro! Ele tem a\n"
	.string "cabeça meio torta...$"

Alola_Tapu_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KOMALA, CRY_MODE_NORMAL
	msgbox Alola_Tapu_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Tapu_EventScript_Pet1_Text::
	.string "Zzz. (Abraça o tronco.)$"

