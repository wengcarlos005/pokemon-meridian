Kalos_Rota21_MapScripts::
	.byte 0

Kalos_Rota21_EventScript_Sign1::
	msgbox Kalos_Rota21_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota21_EventScript_Sign1_Text::
	.string "ESTRADA DA VITÓRIA\p"
	.string "Oito INSÍGNIAS, um caminho.$"

Kalos_Rota21_EventScript_Rival::
	lock
	faceplayer
	msgbox Kalos_Rota21_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_RIVAL_3, Kalos_Rota21_EventScript_Rival_Lose
	msgbox Kalos_Rota21_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_PINSIRITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota21_EventScript_Rival_Intro::
	.string "SERENA: Achei o meu sonho. É subir no\n"
	.string "palco e fazer alguém sorrir!\p"
	.string "Mas antes, uma última batalha de\n"
	.string "vizinhos.$"

Kalos_Rota21_EventScript_Rival_Lose::
	.string "SERENA: Bis! Bis!$"

Kalos_Rota21_EventScript_Rival_After::
	.string "SERENA: Primeira fila na sua final. Vai lá\n"
	.string "e brilha!$"

Kalos_Rota21_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA21_T1, Kalos_Rota21_EventScript_T1_Intro, Kalos_Rota21_EventScript_T1_Lose
	msgbox Kalos_Rota21_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota21_EventScript_T1_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Kalos_Rota21_EventScript_T1_Lose::
	.string "No desenho eu ganhava.$"

Kalos_Rota21_EventScript_T1_After::
	.string "Vou borrar o final.$"

Kalos_Rota21_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA21_T2, Kalos_Rota21_EventScript_T2_Intro, Kalos_Rota21_EventScript_T2_Lose
	msgbox Kalos_Rota21_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota21_EventScript_T2_Intro::
	.string "Este lugar é meu ponto de treino!$"

Kalos_Rota21_EventScript_T2_Lose::
	.string "Tudo bem, a gente divide.$"

Kalos_Rota21_EventScript_T2_After::
	.string "A vista daqui compensa qualquer\n"
	.string "derrota.$"

Kalos_Rota21_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA21_T3, Kalos_Rota21_EventScript_T3_Intro, Kalos_Rota21_EventScript_T3_Lose
	msgbox Kalos_Rota21_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota21_EventScript_T3_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Kalos_Rota21_EventScript_T3_Lose::
	.string "O caminho é todo seu.$"

Kalos_Rota21_EventScript_T3_After::
	.string "Boa viagem. De verdade.$"

Kalos_Rota21_EventScript_Item1::
	finditem ITEM_PP_MAX
	end

Kalos_Rota21_EventScript_Item2::
	finditem ITEM_LIFE_ORB
	end

