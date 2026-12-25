Kalos_Laverre_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Laverre_OnTransition
	.byte 0

Kalos_Laverre_OnTransition::
	call Kalos_Laverre_ShowFabricaBolas
	end

Kalos_Laverre_EventScript_Sign1::
	msgbox Kalos_Laverre_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Laverre_EventScript_Sign1_Text::
	.string "LAVERRE\p"
	.string "Um conto de fadas em cada janela.$"

Kalos_Laverre_EventScript_Sign2::
	msgbox Kalos_Laverre_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Laverre_EventScript_Sign2_Text::
	.string "GINÁSIO DE LAVERRE\p"
	.string "LÍDER: VALERIE\p"
	.string "A estilista feérica!$"

Kalos_Laverre_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Kalos_Laverre_EventScript_GateS_Open
	msgbox Kalos_Laverre_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Laverre_EventScript_GateS_Open::
	setflag FLAG_KALOS_GATE_ROTA14
	goto Regions_EventScript_GateOpens

Kalos_Laverre_EventScript_GateS_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 4 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Kalos_Laverre_EventScript_Npc1::
	msgbox Kalos_Laverre_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Laverre_EventScript_Npc1_Text::
	.string "A árvore gigante é o GINÁSIO. Dizem que\n"
	.string "tem mil e quinhentos anos.$"

Kalos_Laverre_EventScript_Npc2::
	msgbox Kalos_Laverre_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Laverre_EventScript_Npc2_Text::
	.string "No brejo, uma casa conta histórias de\n"
	.string "terror para quem paga.$"

Kalos_Laverre_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SYLVEON, CRY_MODE_NORMAL
	msgbox Kalos_Laverre_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Laverre_EventScript_Pet1_Text::
	.string "Syyyl! (Enrola a fita no seu pulso.)$"

Kalos_Laverre_ShowFabricaBolas::
	goto_if_set FLAG_KALOS_TALE_FABRICABOLAS, Kalos_Laverre_HideFabricaBolas
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Kalos_Laverre_HideFabricaBolas
	clearflag FLAG_TEMP_14
	return

Kalos_Laverre_HideFabricaBolas::
	setflag FLAG_TEMP_14
	return

Kalos_Laverre_EventScript_TaleFabricaBolas::
	lock
	faceplayer
	msgbox Kalos_Laverre_EventScript_TaleFabricaBolas_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_FABRICA_BOLAS, Kalos_Laverre_EventScript_TaleFabricaBolas_F1
	msgbox Kalos_Laverre_EventScript_TaleFabricaBolas_F1_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_TALE_FABRICA_BOLAS, Kalos_Laverre_EventScript_TaleFabricaBolas_F1_Lose
Kalos_Laverre_EventScript_TaleFabricaBolas_F1::
	goto_if_defeated TRAINER_KALOS_TALE_FABRICA_BOLAS_2, Kalos_Laverre_EventScript_TaleFabricaBolas_F2
	msgbox Kalos_Laverre_EventScript_TaleFabricaBolas_F2_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_TALE_FABRICA_BOLAS_2, Kalos_Laverre_EventScript_TaleFabricaBolas_F2_Lose
Kalos_Laverre_EventScript_TaleFabricaBolas_F2::
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Kalos_Laverre_EventScript_TaleFabricaBolas_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_FABRICABOLAS
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Laverre_EventScript_TaleFabricaBolas_Text::
	.string "A EQUIPE FLARE tomou a FÁBRICA DE POKé\n"
	.string "BOLAS! Eu sou o presidente e estou\l"
	.string "trancado para FORA!\p"
	.string "Eles querem todas as bolas de KALOS.\n"
	.string "Por favor, me ajude!$"

Kalos_Laverre_EventScript_TaleFabricaBolas_F1_Intro::
	.string "CELOSIA: O que é mais bonito: mil bolas\n"
	.string "ou nenhuma?$"

Kalos_Laverre_EventScript_TaleFabricaBolas_F1_Lose::
	.string "CELOSIA: Ninguém avisou que você vinha!$"

Kalos_Laverre_EventScript_TaleFabricaBolas_F2_Intro::
	.string "BRYONY: Dois contra um seria covardia.\n"
	.string "Então é um de cada vez.$"

Kalos_Laverre_EventScript_TaleFabricaBolas_F2_Lose::
	.string "BRYONY: Recalculando... derrota.$"

Kalos_Laverre_EventScript_TaleFabricaBolas_After::
	.string "PRESIDENTE: Salvou a fábrica! Escolher\n"
	.string "um prêmio? Bobagem. Leve a melhor bola\l"
	.string "que existe!$"

