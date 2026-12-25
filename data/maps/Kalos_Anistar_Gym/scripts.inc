Kalos_Anistar_Gym_MapScripts::
	.byte 0

Kalos_Anistar_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ANISTAR_GYM_T1, Kalos_Anistar_Gym_EventScript_T1_Intro, Kalos_Anistar_Gym_EventScript_T1_Lose
	msgbox Kalos_Anistar_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Anistar_Gym_EventScript_T1_Intro::
	.string "O vento virou. Sinal de batalha!$"

Kalos_Anistar_Gym_EventScript_T1_Lose::
	.string "Virou para o seu lado.$"

Kalos_Anistar_Gym_EventScript_T1_After::
	.string "Quando ele vira de novo, me avisa.$"

Kalos_Anistar_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ANISTAR_GYM_T2, Kalos_Anistar_Gym_EventScript_T2_Intro, Kalos_Anistar_Gym_EventScript_T2_Lose
	msgbox Kalos_Anistar_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Anistar_Gym_EventScript_T2_Intro::
	.string "Eu nunca vi essa tática nos livros.$"

Kalos_Anistar_Gym_EventScript_T2_Lose::
	.string "Vou ter que comprar outro livro.$"

Kalos_Anistar_Gym_EventScript_T2_After::
	.string "Capítulo um: não subestime viajantes.$"

Kalos_Anistar_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Kalos_Anistar_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Kalos_Anistar_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_OLYMPIA
	trainerbattle_no_intro TRAINER_KALOS_LEADER_OLYMPIA, Kalos_Anistar_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_KALOS_GATE_ROTA18
	message Kalos_Anistar_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SLOWBRONITE
Kalos_Anistar_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Anistar_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Anistar_Gym_EventScript_Leader_Intro::
	.string "OLYMPIA: O ritual começa. As estrelas\n"
	.string "mostram dois futuros.\p"
	.string "Num deles, você chora. No outro, também,\n"
	.string "mas de alegria.\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Kalos_Anistar_Gym_EventScript_Leader_Lose::
	.string "OLYMPIA: Então era o outro.$"

Kalos_Anistar_Gym_EventScript_Leader_After::
	.string "OLYMPIA: A INSÍGNIA PSÍQUICA. Um\n"
	.string "último inverno separa você da LIGA.$"

Kalos_Anistar_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PSÍQUICA\n"
	.string "de OLYMPIA!$"

