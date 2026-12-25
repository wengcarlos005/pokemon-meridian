Kalos_Lumiose_Gym_MapScripts::
	.byte 0

Kalos_Lumiose_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_LUMIOSE_GYM_T1, Kalos_Lumiose_Gym_EventScript_T1_Intro, Kalos_Lumiose_Gym_EventScript_T1_Lose
	msgbox Kalos_Lumiose_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Lumiose_Gym_EventScript_T1_Intro::
	.string "O meu time é pequeno, mas é família.$"

Kalos_Lumiose_Gym_EventScript_T1_Lose::
	.string "A família precisa de descanso.$"

Kalos_Lumiose_Gym_EventScript_T1_After::
	.string "Ninguém fica para trás. Nunca.$"

Kalos_Lumiose_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_LUMIOSE_GYM_T2, Kalos_Lumiose_Gym_EventScript_T2_Intro, Kalos_Lumiose_Gym_EventScript_T2_Lose
	msgbox Kalos_Lumiose_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Lumiose_Gym_EventScript_T2_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Kalos_Lumiose_Gym_EventScript_T2_Lose::
	.string "Todinho seu.$"

Kalos_Lumiose_Gym_EventScript_T2_After::
	.string "Guarde bem. Eu dou pouco.$"

Kalos_Lumiose_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Kalos_Lumiose_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Kalos_Lumiose_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_CLEMONT
	trainerbattle_no_intro TRAINER_KALOS_LEADER_CLEMONT, Kalos_Lumiose_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	message Kalos_Lumiose_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MANECTITE
Kalos_Lumiose_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Lumiose_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Lumiose_Gym_EventScript_Leader_Intro::
	.string "CLEMONT: A ciência avança, e o futuro é\n"
	.string "agora!\p"
	.string "A minha irmã BONNIE está gravando,\n"
	.string "então não me humilhe, sim?$"

Kalos_Lumiose_Gym_EventScript_Leader_Lose::
	.string "CLEMONT: Curto-circuito! E a BONNIE\n"
	.string "gravou.$"

Kalos_Lumiose_Gym_EventScript_Leader_After::
	.string "CLEMONT: A INSÍGNIA VOLTAGEM é sua! A\n"
	.string "sua próxima parada é LAVERRE, pelo\l"
	.string "brejo da ROTA 14. Lá tudo é\l"
	.string "cor-de-rosa!$"

Kalos_Lumiose_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA VOLTAGEM\n"
	.string "de CLEMONT!$"

