Hisui_Celestica_MapScripts::
	.byte 0

Hisui_Celestica_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Hisui_Celestica_EventScript_Sign1::
	msgbox Hisui_Celestica_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Celestica_EventScript_Sign1_Text::
	.string "RUÍNAS DE CELÉSTICA\p"
	.string "O povo que veio antes.$"

Hisui_Celestica_EventScript_Sign2::
	msgbox Hisui_Celestica_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Celestica_EventScript_Sign2_Text::
	.string "ARENA LUNAR\p"
	.string "GUARDIÃO: MELLI\p"
	.string "O maior, segundo ele mesmo!$"

Hisui_Celestica_EventScript_GateW::
	msgbox Hisui_Celestica_EventScript_GateW_Text, MSGBOX_NPC
	end

Hisui_Celestica_EventScript_GateW_Text::
	.string "GALÁXIA: Ordem do comandante: ninguém\n"
	.string "passa enquanto o céu não fechar. Fale\l"
	.string "com quem manda, nas ruínas de\l"
	.string "CELÉSTICA.$"

Hisui_Celestica_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Hisui_Celestica_EventScript_GateE_Open
	msgbox Hisui_Celestica_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Celestica_EventScript_GateE_Open::
	setflag FLAG_HISUI_GATE_GELO1
	goto Regions_EventScript_GateOpens

Hisui_Celestica_EventScript_GateE_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 6 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Hisui_Celestica_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Hisui_Celestica_EventScript_GateN_Open
	msgbox Hisui_Celestica_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Celestica_EventScript_GateN_Open::
	setflag FLAG_HISUI_GATE_CORONET2
	goto Regions_EventScript_GateOpens

Hisui_Celestica_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 8 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Hisui_Celestica_EventScript_Npc1::
	msgbox Hisui_Celestica_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Celestica_EventScript_Npc1_Text::
	.string "Nestas paredes há dez desenhos, em\n"
	.string "círculo. Uma linha passa por todos. Um\l"
	.string "meridiano?$"

Hisui_Celestica_EventScript_Npc2::
	msgbox Hisui_Celestica_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Celestica_EventScript_Npc2_Text::
	.string "O MELLI escreve poemas sobre si mesmo.\n"
	.string "Longos.$"

Hisui_Celestica_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ELECTRODE_HISUI, CRY_MODE_NORMAL
	msgbox Hisui_Celestica_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Celestica_EventScript_Pet1_Text::
	.string "Bzz! (Sorri antes de explodir.)$"

