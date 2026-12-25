Sinnoh_Sunyshore_Gym_MapScripts::
	.byte 0

Sinnoh_Sunyshore_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_SUNYSHORE_GYM_T1, Sinnoh_Sunyshore_Gym_EventScript_T1_Intro, Sinnoh_Sunyshore_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Sunyshore_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Sunyshore_Gym_EventScript_T1_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Sinnoh_Sunyshore_Gym_EventScript_T1_Lose::
	.string "Todinho seu.$"

Sinnoh_Sunyshore_Gym_EventScript_T1_After::
	.string "Guarde bem. Eu dou pouco.$"

Sinnoh_Sunyshore_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_SUNYSHORE_GYM_T2, Sinnoh_Sunyshore_Gym_EventScript_T2_Intro, Sinnoh_Sunyshore_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Sunyshore_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Sunyshore_Gym_EventScript_T2_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Sinnoh_Sunyshore_Gym_EventScript_T2_Lose::
	.string "Mais uma para a sua lista.$"

Sinnoh_Sunyshore_Gym_EventScript_T2_After::
	.string "Continue. Eu torço por você.$"

Sinnoh_Sunyshore_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Sinnoh_Sunyshore_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Sinnoh_Sunyshore_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_VOLKNER
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_VOLKNER, Sinnoh_Sunyshore_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_SINNOH_GATE_ROTA223
	message Sinnoh_Sunyshore_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MANECTITE
Sinnoh_Sunyshore_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Sunyshore_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Sunyshore_Gym_EventScript_Leader_Intro::
	.string "VOLKNER: Faz tempo que ninguém me faz\n"
	.string "sorrir numa batalha.\p"
	.string "Você veio de longe. Me faça sentir de\n"
	.string "novo!$"

Sinnoh_Sunyshore_Gym_EventScript_Leader_Lose::
	.string "VOLKNER: ...Ha! Haha! Isso foi\n"
	.string "eletrizante!$"

Sinnoh_Sunyshore_Gym_EventScript_Leader_After::
	.string "VOLKNER: Eu lembrei por que virei LÍDER.\n"
	.string "A INSÍGNIA DO FAROL é sua. Vá para a\l"
	.string "LIGA!$"

Sinnoh_Sunyshore_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FAROL de\n"
	.string "VOLKNER!$"

