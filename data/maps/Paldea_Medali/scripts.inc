Paldea_Medali_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Medali_OnTransition
	.byte 0

Paldea_Medali_OnTransition::
	call Paldea_Medali_ShowKieran
	end

Paldea_Medali_EventScript_Sign1::
	msgbox Paldea_Medali_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Medali_EventScript_Sign1_Text::
	.string "MEDALI\p"
	.string "A cidade que cheira a almoço.$"

Paldea_Medali_EventScript_Sign2::
	msgbox Paldea_Medali_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Medali_EventScript_Sign2_Text::
	.string "GINÁSIO DE MEDALI\p"
	.string "LÍDER: LARRY\p"
	.string "O funcionário mais comum do mundo!$"

Paldea_Medali_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 5, Paldea_Medali_EventScript_GateN_Open
	msgbox Paldea_Medali_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Medali_EventScript_GateN_Open::
	setflag FLAG_PALDEA_GATE_GLASEADO
	goto Regions_EventScript_GateOpens

Paldea_Medali_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 5 INSÍGNIAs\n"
	.string "desta região.$"

Paldea_Medali_EventScript_Npc1::
	msgbox Paldea_Medali_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Medali_EventScript_Npc1_Text::
	.string "O LARRY pede sempre o mesmo prato, no\n"
	.string "mesmo horário, com a mesma cara.$"

Paldea_Medali_EventScript_Npc2::
	msgbox Paldea_Medali_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Medali_EventScript_Npc2_Text::
	.string "O prato secreto só sai para quem sabe a\n"
	.string "senha. Eu sei. Não conto.$"

Paldea_Medali_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DUDUNSPARCE_TWO_SEGMENT, CRY_MODE_NORMAL
	msgbox Paldea_Medali_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Medali_EventScript_Pet1_Text::
	.string "... (Muito, muito comprido.)$"

Paldea_Medali_ShowKieran::
	goto_if_set FLAG_PALDEA_TALE_KIERAN, Paldea_Medali_HideKieran
	goto_if_unset FLAG_SYS_GAME_CLEAR, Paldea_Medali_HideKieran
	clearflag FLAG_TEMP_14
	return

Paldea_Medali_HideKieran::
	setflag FLAG_TEMP_14
	return

Paldea_Medali_EventScript_TaleKieran::
	lock
	faceplayer
	msgbox Paldea_Medali_EventScript_TaleKieran_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_KIERAN, Paldea_Medali_EventScript_TaleKieran_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_KIERAN, Paldea_Medali_EventScript_TaleKieran_F1_Lose
Paldea_Medali_EventScript_TaleKieran_F1::
	giveitem ITEM_SYRUPY_APPLE, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Medali_EventScript_TaleKieran_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_KIERAN
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Medali_EventScript_TaleKieran_Text::
	.string "KIERAN: Oi... Eu sou o KIERAN, de\n"
	.string "KITAKAMI. Vim pelo intercâmbio com a\l"
	.string "minha irmã, a CARMINE.\p"
	.string "Lá na vila todo mundo tem medo do OGRO.\n"
	.string "Eu acho ele LEGAL.\p"
	.string "Se eu ganhar de você, será que ele me\n"
	.string "escolhe?$"

Paldea_Medali_EventScript_TaleKieran_F1_Lose::
	.string "KIERAN: Por que é sempre VOCÊ?!$"

Paldea_Medali_EventScript_TaleKieran_After::
	.string "KIERAN: ...Tá. Eu ainda chego lá.\p"
	.string "A verdade é esta: o OGRO é a OGERPON, e\n"
	.string "os vilões eram os TRÊS HERÓIS da\l"
	.string "estátua. Eles acordaram.\p"
	.string "Procure as máscaras na ROTA SUL 6. E...\n"
	.string "cuida dela, por favor.$"

