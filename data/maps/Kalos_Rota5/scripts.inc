Kalos_Rota5_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Rota5_OnTransition
	.byte 0

Kalos_Rota5_OnTransition::
	call Kalos_Rota5_ShowGrutaBrilho
	end

Kalos_Rota5_EventScript_Sign1::
	msgbox Kalos_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Vinhedos e CASTELO DE CAMPHRIER.\n"
	.string "Oeste: CYLLAGE$"

Kalos_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA5_T1, Kalos_Rota5_EventScript_T1_Intro, Kalos_Rota5_EventScript_T1_Lose
	msgbox Kalos_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T1_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Kalos_Rota5_EventScript_T1_Lose::
	.string "Você passou por cima.$"

Kalos_Rota5_EventScript_T1_After::
	.string "Treino é todo dia, chuva ou sol.$"

Kalos_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA5_T2, Kalos_Rota5_EventScript_T2_Intro, Kalos_Rota5_EventScript_T2_Lose
	msgbox Kalos_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T2_Intro::
	.string "Ei! Olho no olho é desafio!$"

Kalos_Rota5_EventScript_T2_Lose::
	.string "Vou andar olhando para o chão.$"

Kalos_Rota5_EventScript_T2_After::
	.string "Achei uma moeda assim, uma vez.$"

Kalos_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA5_T3, Kalos_Rota5_EventScript_T3_Intro, Kalos_Rota5_EventScript_T3_Lose
	msgbox Kalos_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T3_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Kalos_Rota5_EventScript_T3_Lose::
	.string "Um dia. Hoje não.$"

Kalos_Rota5_EventScript_T3_After::
	.string "Deixa um lugar para mim lá.$"

Kalos_Rota5_EventScript_Item1::
	finditem ITEM_SHINY_STONE
	end

Kalos_Rota5_EventScript_Item2::
	finditem ITEM_GREAT_BALL
	end

Kalos_Rota5_ShowGrutaBrilho::
	goto_if_set FLAG_KALOS_TALE_GRUTABRILHO, Kalos_Rota5_HideGrutaBrilho
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Kalos_Rota5_HideGrutaBrilho
	clearflag FLAG_TEMP_14
	return

Kalos_Rota5_HideGrutaBrilho::
	setflag FLAG_TEMP_14
	return

Kalos_Rota5_EventScript_TaleGrutaBrilho::
	lock
	faceplayer
	msgbox Kalos_Rota5_EventScript_TaleGrutaBrilho_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_GRUTA_BRILHO, Kalos_Rota5_EventScript_TaleGrutaBrilho_F1
	trainerbattle_no_intro TRAINER_KALOS_TALE_GRUTA_BRILHO, Kalos_Rota5_EventScript_TaleGrutaBrilho_F1_Lose
Kalos_Rota5_EventScript_TaleGrutaBrilho_F1::
	giveitem ITEM_SAIL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Kalos_Rota5_EventScript_TaleGrutaBrilho_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_GRUTABRILHO
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota5_EventScript_TaleGrutaBrilho_Text::
	.string "FLARE: Fora da GRUTA BRILHO! Os fósseis\n"
	.string "e as pedras são da EQUIPE FLARE.\p"
	.string "Este terno custou cinco milhões. Se\n"
	.string "sujar, você paga!$"

Kalos_Rota5_EventScript_TaleGrutaBrilho_F1_Lose::
	.string "FLARE: O meu terno!$"

Kalos_Rota5_EventScript_TaleGrutaBrilho_After::
	.string "FLARE: Que falta de estilo... perder para\n"
	.string "um turista!\p"
	.string "(Ele deixou cair um FÓSSIL na pressa.)$"

