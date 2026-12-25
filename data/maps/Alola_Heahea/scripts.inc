Alola_Heahea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Heahea_OnTransition
	.byte 0

Alola_Heahea_OnTransition::
	call Alola_Heahea_ShowUltra
	end

Alola_Heahea_EventScript_Sign1::
	msgbox Alola_Heahea_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Heahea_EventScript_Sign1_Text::
	.string "HEAHEA\p"
	.string "Hotéis e pores do sol.$"

Alola_Heahea_EventScript_Sign2::
	msgbox Alola_Heahea_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Heahea_EventScript_Sign2_Text::
	.string "PROVA DO RIACHO\p"
	.string "CAPITÃ: LANA\p"
	.string "Pescadora de mentirinhas!$"

Alola_Heahea_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Alola_Heahea_EventScript_GateN_Open
	msgbox Alola_Heahea_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Alola_Heahea_EventScript_GateN_Open::
	setflag FLAG_ALOLA_GATE_ROTA5
	goto Regions_EventScript_GateOpens

Alola_Heahea_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 2 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Alola_Heahea_EventScript_Npc1::
	msgbox Alola_Heahea_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Heahea_EventScript_Npc1_Text::
	.string "A LANA disse que pescou um KYOGRE. Ela\n"
	.string "disse isso com a cara mais séria.$"

Alola_Heahea_EventScript_Npc2::
	msgbox Alola_Heahea_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Heahea_EventScript_Npc2_Text::
	.string "Vim por uma semana. Isso foi há dois\n"
	.string "anos.$"

Alola_Heahea_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ORICORIO_PAU, CRY_MODE_NORMAL
	msgbox Alola_Heahea_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Heahea_EventScript_Pet1_Text::
	.string "Ori! (Balança o quadril.)$"

Alola_Heahea_ShowUltra::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Heahea_HideUltra
	clearflag FLAG_TEMP_14
	return

Alola_Heahea_HideUltra::
	setflag FLAG_TEMP_14
	return

Alola_Heahea_EventScript_TaleUltra::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_TALE_ULTRA, Alola_Heahea_EventScript_TaleUltra_Done
	msgbox Alola_Heahea_EventScript_TaleUltra_Text, MSGBOX_DEFAULT
	giveitem ITEM_BEAST_BALL, 20
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_TALE_ULTRA
Alola_Heahea_EventScript_TaleUltra_Done::
	msgbox Alola_Heahea_EventScript_TaleUltra_After, MSGBOX_DEFAULT
	release
	end

Alola_Heahea_EventScript_TaleUltra_Text::
	.string "ANABEL: POLÍCIA INTERNACIONAL,\n"
	.string "divisão das ULTRACRIATURAS. Eu sou a\l"
	.string "ANABEL. O LOOKER trabalha comigo.\p"
	.string "Os buracos no céu fecharam, mas dez\n"
	.string "criaturas ficaram perdidas por aqui.\l"
	.string "Elas têm medo, só isso.\p"
	.string "Procure a fenda na ROTA 17 e dê a elas\n"
	.string "uma casa. Leve estas bolas.$"

Alola_Heahea_EventScript_TaleUltra_After::
	.string "ANABEL: Eu também caí de um buraco\n"
	.string "desses, há muito tempo. Alguém me deu\l"
	.string "uma casa. Obrigada.$"

