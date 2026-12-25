Galar_Ballonlea_Gym_MapScripts::
	.byte 0

Galar_Ballonlea_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_BALLONLEA_GYM_T1, Galar_Ballonlea_Gym_EventScript_T1_Intro, Galar_Ballonlea_Gym_EventScript_T1_Lose
	msgbox Galar_Ballonlea_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Ballonlea_Gym_EventScript_T1_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Galar_Ballonlea_Gym_EventScript_T1_Lose::
	.string "Coragem eu tive.$"

Galar_Ballonlea_Gym_EventScript_T1_After::
	.string "Vou contar para ele que foi por pouco.$"

Galar_Ballonlea_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_BALLONLEA_GYM_T2, Galar_Ballonlea_Gym_EventScript_T2_Intro, Galar_Ballonlea_Gym_EventScript_T2_Lose
	msgbox Galar_Ballonlea_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Ballonlea_Gym_EventScript_T2_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Galar_Ballonlea_Gym_EventScript_T2_Lose::
	.string "Mais uma para a sua lista.$"

Galar_Ballonlea_Gym_EventScript_T2_After::
	.string "Continue. Eu torço por você.$"

Galar_Ballonlea_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Galar_Ballonlea_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Galar_Ballonlea_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_OPAL
	trainerbattle_no_intro TRAINER_GALAR_LEADER_OPAL, Galar_Ballonlea_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	setflag FLAG_GALAR_GATE_ROTA8
	message Galar_Ballonlea_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GARDEVOIRITE
Galar_Ballonlea_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Ballonlea_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Ballonlea_Gym_EventScript_Leader_Intro::
	.string "OPAL: Setenta anos e ainda procuro\n"
	.string "alguém com BASTANTE rosa.\p"
	.string "Pergunta: quantos anos eu tenho?\n"
	.string "Errou. Dezesseis!$"

Galar_Ballonlea_Gym_EventScript_Leader_Lose::
	.string "OPAL: Hihi! Que rosa você tem por\n"
	.string "dentro!$"

Galar_Ballonlea_Gym_EventScript_Leader_After::
	.string "OPAL: A INSÍGNIA FADA é sua, querido. Vá\n"
	.string "para a neve e volte com as bochechas\l"
	.string "coradas.$"

Galar_Ballonlea_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FADA de\n"
	.string "OPAL!$"

