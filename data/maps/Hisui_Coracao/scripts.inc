Hisui_Coracao_MapScripts::
	.byte 0

Hisui_Coracao_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Hisui_Coracao_EventScript_Sign1::
	msgbox Hisui_Coracao_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Coracao_EventScript_Sign1_Text::
	.string "CORAÇÃO DA CAMPINA\p"
	.string "Cinco trilhas se cruzam aqui.$"

Hisui_Coracao_EventScript_Sign2::
	msgbox Hisui_Coracao_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Coracao_EventScript_Sign2_Text::
	.string "ALTAR DE WYRDEER\p"
	.string "GUARDIÃ: MAI\p"
	.string "Fale baixo com ele.$"

Hisui_Coracao_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Hisui_Coracao_EventScript_GateW_Open
	msgbox Hisui_Coracao_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coracao_EventScript_GateW_Open::
	setflag FLAG_HISUI_GATE_CAMPOS2
	goto Regions_EventScript_GateOpens

Hisui_Coracao_EventScript_GateW_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 1 INSÍGNIA e eu abro com\n"
	.string "prazer.$"

Hisui_Coracao_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Hisui_Coracao_EventScript_GateE_Open
	msgbox Hisui_Coracao_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coracao_EventScript_GateE_Open::
	setflag FLAG_HISUI_GATE_CHARCO1
	goto Regions_EventScript_GateOpens

Hisui_Coracao_EventScript_GateE_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 2 INSÍGNIAs\n"
	.string "desta região.$"

Hisui_Coracao_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Hisui_Coracao_EventScript_GateN_Open
	msgbox Hisui_Coracao_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coracao_EventScript_GateN_Open::
	setflag FLAG_HISUI_GATE_CORONET1
	goto Regions_EventScript_GateOpens

Hisui_Coracao_EventScript_GateN_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Hisui_Coracao_EventScript_Npc1::
	msgbox Hisui_Coracao_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Coracao_EventScript_Npc1_Text::
	.string "Oeste: a ÁRVORE GRANDE. Leste: o\n"
	.string "charco. Norte: a montanha onde ninguém\l"
	.string "fala alto.$"

Hisui_Coracao_EventScript_Npc2::
	msgbox Hisui_Coracao_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Coracao_EventScript_Npc2_Text::
	.string "Eu montei a barraca em cima de um\n"
	.string "STANTLER. Ele levantou.$"

Hisui_Coracao_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WYRDEER, CRY_MODE_NORMAL
	msgbox Hisui_Coracao_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Coracao_EventScript_Pet1_Text::
	.string "Drrr. (Oferece as costas.)$"

