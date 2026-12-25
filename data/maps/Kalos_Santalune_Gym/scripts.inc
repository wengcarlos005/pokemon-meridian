Kalos_Santalune_Gym_MapScripts::
	.byte 0

Kalos_Santalune_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_SANTALUNE_GYM_T1, Kalos_Santalune_Gym_EventScript_T1_Intro, Kalos_Santalune_Gym_EventScript_T1_Lose
	msgbox Kalos_Santalune_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Santalune_Gym_EventScript_T1_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Kalos_Santalune_Gym_EventScript_T1_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Kalos_Santalune_Gym_EventScript_T1_After::
	.string "Fica mais um pouquinho?$"

Kalos_Santalune_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_SANTALUNE_GYM_T2, Kalos_Santalune_Gym_EventScript_T2_Intro, Kalos_Santalune_Gym_EventScript_T2_Lose
	msgbox Kalos_Santalune_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Santalune_Gym_EventScript_T2_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Kalos_Santalune_Gym_EventScript_T2_Lose::
	.string "O dia ainda não acabou... acabou?$"

Kalos_Santalune_Gym_EventScript_T2_After::
	.string "Prometo de novo amanhã.$"

Kalos_Santalune_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Kalos_Santalune_Gym_EventScript_Leader_Beaten
	msgbox Kalos_Santalune_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_VIOLA
	trainerbattle_no_intro TRAINER_KALOS_LEADER_VIOLA, Kalos_Santalune_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_KALOS_GATE_ROTA4
	message Kalos_Santalune_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_BEEDRILLITE
Kalos_Santalune_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Santalune_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Santalune_Gym_EventScript_Leader_Intro::
	.string "VIOLA: Esse olhar determinado...\n"
	.string "Fotogênico! Não se mexa.\p"
	.string "Quer dizer, mexa-se! É uma batalha!$"

Kalos_Santalune_Gym_EventScript_Leader_Lose::
	.string "VIOLA: Que clique! Você na vitória!$"

Kalos_Santalune_Gym_EventScript_Leader_After::
	.string "VIOLA: A INSÍGNIA INSETO! LUMIOSE é o\n"
	.string "centro de tudo, mas a torre está sem\l"
	.string "luz. Comece pelo oeste, em CYLLAGE.$"

Kalos_Santalune_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA INSETO de\n"
	.string "VIOLA!$"

