Orange_Tangelo_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Tangelo_OnTransition
	.byte 0

Orange_Tangelo_OnTransition::
	call Orange_Tangelo_ShowRocket
	end

Orange_Tangelo_EventScript_Sign1::
	msgbox Orange_Tangelo_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Tangelo_EventScript_Sign1_Text::
	.string "SELVA DE TANGELO\p"
	.string "Cuidado com os cipós. Alguns são\n"
	.string "TANGELA.$"

Orange_Tangelo_EventScript_Rival::
	lock
	faceplayer
	msgbox Orange_Tangelo_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ORANGE_RIVAL_1, Orange_Tangelo_EventScript_Rival_Lose
	msgbox Orange_Tangelo_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_SCIZORITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ORANGE_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Orange_Tangelo_EventScript_Rival_Intro::
	.string "Espera! Não se mexe!\p"
	.string "...Pronto, desenhei. Eu sou o TRACEY,\n"
	.string "observador de POKéMON.\p"
	.string "Agora quero desenhar você em ação!$"

Orange_Tangelo_EventScript_Rival_Lose::
	.string "TRACEY: Quase não deu tempo de\n"
	.string "desenhar!$"

Orange_Tangelo_EventScript_Rival_After::
	.string "TRACEY: O traço do vencedor é\n"
	.string "diferente. Toma, comprei a mais!$"

Orange_Tangelo_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_TANGELO_T1, Orange_Tangelo_EventScript_T1_Intro, Orange_Tangelo_EventScript_T1_Lose
	msgbox Orange_Tangelo_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Tangelo_EventScript_T1_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Orange_Tangelo_EventScript_T1_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Orange_Tangelo_EventScript_T1_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Orange_Tangelo_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_TANGELO_T2, Orange_Tangelo_EventScript_T2_Intro, Orange_Tangelo_EventScript_T2_Lose
	msgbox Orange_Tangelo_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Tangelo_EventScript_T2_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Orange_Tangelo_EventScript_T2_Lose::
	.string "Todinho seu.$"

Orange_Tangelo_EventScript_T2_After::
	.string "Guarde bem. Eu dou pouco.$"

Orange_Tangelo_EventScript_T3::
	trainerbattle_single TRAINER_ORANGE_TANGELO_T3, Orange_Tangelo_EventScript_T3_Intro, Orange_Tangelo_EventScript_T3_Lose
	msgbox Orange_Tangelo_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Orange_Tangelo_EventScript_T3_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Orange_Tangelo_EventScript_T3_Lose::
	.string "Ele estranhou o clima.$"

Orange_Tangelo_EventScript_T3_After::
	.string "Um dia volto com ele para a terra dele.$"

Orange_Tangelo_EventScript_T4::
	trainerbattle_single TRAINER_ORANGE_TANGELO_T4, Orange_Tangelo_EventScript_T4_Intro, Orange_Tangelo_EventScript_T4_Lose
	msgbox Orange_Tangelo_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Orange_Tangelo_EventScript_T4_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Orange_Tangelo_EventScript_T4_Lose::
	.string "Era só uma pedra.$"

Orange_Tangelo_EventScript_T4_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Orange_Tangelo_EventScript_Item1::
	finditem ITEM_LEAF_STONE
	end

Orange_Tangelo_EventScript_Item2::
	finditem ITEM_PP_UP
	end

Orange_Tangelo_ShowRocket::
	goto_if_set FLAG_ORANGE_TALE_ROCKET, Orange_Tangelo_HideRocket
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Orange_Tangelo_HideRocket
	clearflag FLAG_TEMP_14
	return

Orange_Tangelo_HideRocket::
	setflag FLAG_TEMP_14
	return

Orange_Tangelo_EventScript_TaleRocket::
	lock
	faceplayer
	msgbox Orange_Tangelo_EventScript_TaleRocket_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ORANGE_TALE_ROCKET, Orange_Tangelo_EventScript_TaleRocket_F1
	trainerbattle_no_intro TRAINER_ORANGE_TALE_ROCKET, Orange_Tangelo_EventScript_TaleRocket_F1_Lose
Orange_Tangelo_EventScript_TaleRocket_F1::
	goto_if_defeated TRAINER_ORANGE_TALE_ROCKET_2, Orange_Tangelo_EventScript_TaleRocket_F2
	msgbox Orange_Tangelo_EventScript_TaleRocket_F2_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ORANGE_TALE_ROCKET_2, Orange_Tangelo_EventScript_TaleRocket_F2_Lose
Orange_Tangelo_EventScript_TaleRocket_F2::
	giveitem ITEM_SUPER_POTION, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_LAVA_COOKIE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Orange_Tangelo_EventScript_TaleRocket_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ORANGE_TALE_ROCKET
	fadescreen FADE_FROM_BLACK
	release
	end

Orange_Tangelo_EventScript_TaleRocket_Text::
	.string "Para proteger o mundo da devastação...\p"
	.string "...e unir as pessoas da nossa nação!\p"
	.string "JESSIE! JAMES!\p"
	.string "MEOWTH: Miau! É isso aí! Passa o POKéMON\n"
	.string "raro, moleque!$"

Orange_Tangelo_EventScript_TaleRocket_F1_Lose::
	.string "JESSIE: O meu cabelo!$"

Orange_Tangelo_EventScript_TaleRocket_F2_Intro::
	.string "JAMES: Agora eu! VICTREEBEL, NÃO A\n"
	.string "MINHA CABEÇA!$"

Orange_Tangelo_EventScript_TaleRocket_F2_Lose::
	.string "JAMES: Me solta, VICTREEBEL!$"

Orange_Tangelo_EventScript_TaleRocket_After::
	.string "JESSIE: A equipe ROCKET está decolando\n"
	.string "de novooooo!\p"
	.string "(Um pontinho brilha no céu. Eles\n"
	.string "esqueceram o almoço.)$"

