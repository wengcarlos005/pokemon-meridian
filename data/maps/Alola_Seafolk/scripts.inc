Alola_Seafolk_MapScripts::
	.byte 0

Alola_Seafolk_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Seafolk_EventScript_Sign1::
	msgbox Alola_Seafolk_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Seafolk_EventScript_Sign1_Text::
	.string "VILA DO POVO DO MAR\p"
	.string "Casas que navegam.$"

Alola_Seafolk_EventScript_Sign2::
	msgbox Alola_Seafolk_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Seafolk_EventScript_Sign2_Text::
	.string "GRANDE PROVA DE PONI\p"
	.string "KAHUNA: HAPU\p"
	.string "A menina e o seu MUDSDALE!$"

Alola_Seafolk_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 7, Alola_Seafolk_EventScript_GateE_Open
	msgbox Alola_Seafolk_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Alola_Seafolk_EventScript_GateE_Open::
	setflag FLAG_ALOLA_GATE_CANION
	goto Regions_EventScript_GateOpens

Alola_Seafolk_EventScript_GateE_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 7 INSÍGNIAs\n"
	.string "desta região.$"

Alola_Seafolk_EventScript_Npc1::
	msgbox Alola_Seafolk_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Seafolk_EventScript_Npc1_Text::
	.string "O nosso barco parece um POKéMON\n"
	.string "gigante. Assim os de verdade não\l"
	.string "atacam.$"

Alola_Seafolk_EventScript_Npc2::
	msgbox Alola_Seafolk_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Seafolk_EventScript_Npc2_Text::
	.string "A HAPU é nova, mas a voz dela tem cem\n"
	.string "anos.$"

Alola_Seafolk_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DHELMISE, CRY_MODE_NORMAL
	msgbox Alola_Seafolk_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Seafolk_EventScript_Pet1_Text::
	.string "... (A âncora respira.)$"

