Unova_Rota3_MapScripts::
	.byte 0

Unova_Rota3_EventScript_Sign1::
	msgbox Unova_Rota3_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota3_EventScript_Sign1_Text::
	.string "ROTA 3\p"
	.string "Leste: STRIATON - Oeste: NACRENE$"

Unova_Rota3_EventScript_Rival::
	lock
	faceplayer
	msgbox Unova_Rota3_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_UNOVA_RIVAL_1, Unova_Rota3_EventScript_Rival_Lose
	msgbox Unova_Rota3_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_ABSOLITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota3_EventScript_Rival_Intro::
	.string "N: O seu POKéMON... ele falou agora. Você\n"
	.string "não ouviu?\p"
	.string "Ele disse que confia em você. Eu quero\n"
	.string "entender por quê. Lute comigo.$"

Unova_Rota3_EventScript_Rival_Lose::
	.string "N: Então é isso que ele sente.$"

Unova_Rota3_EventScript_Rival_After::
	.string "N: O mundo é feito de fórmulas, e você\n"
	.string "não cabe em nenhuma. Fique com isto.$"

Unova_Rota3_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA3_T1, Unova_Rota3_EventScript_T1_Intro, Unova_Rota3_EventScript_T1_Lose
	msgbox Unova_Rota3_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota3_EventScript_T1_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Unova_Rota3_EventScript_T1_Lose::
	.string "A notícia é que eu perdi.$"

Unova_Rota3_EventScript_T1_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Unova_Rota3_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA3_T2, Unova_Rota3_EventScript_T2_Intro, Unova_Rota3_EventScript_T2_Lose
	msgbox Unova_Rota3_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota3_EventScript_T2_Intro::
	.string "Não me subestime, eu li o manual inteiro!$"

Unova_Rota3_EventScript_T2_Lose::
	.string "O manual não tinha você.$"

Unova_Rota3_EventScript_T2_After::
	.string "Vou escrever um capítulo novo.$"

Unova_Rota3_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA3_T3, Unova_Rota3_EventScript_T3_Intro, Unova_Rota3_EventScript_T3_Lose
	msgbox Unova_Rota3_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota3_EventScript_T3_Intro::
	.string "O café acabou, a coragem não!$"

Unova_Rota3_EventScript_T3_Lose::
	.string "Agora acabaram os dois.$"

Unova_Rota3_EventScript_T3_After::
	.string "O próximo café é por sua conta.$"

Unova_Rota3_EventScript_Item1::
	finditem ITEM_EVIOLITE
	end

Unova_Rota3_EventScript_Item2::
	finditem ITEM_GREAT_BALL
	end

