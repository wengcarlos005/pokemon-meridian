Sinnoh_Hearthome_Gym_MapScripts::
	.byte 0

Sinnoh_Hearthome_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_HEARTHOME_GYM_T1, Sinnoh_Hearthome_Gym_EventScript_T1_Intro, Sinnoh_Hearthome_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Hearthome_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Hearthome_Gym_EventScript_T1_Intro::
	.string "O vento virou. Sinal de batalha!$"

Sinnoh_Hearthome_Gym_EventScript_T1_Lose::
	.string "Virou para o seu lado.$"

Sinnoh_Hearthome_Gym_EventScript_T1_After::
	.string "Quando ele vira de novo, me avisa.$"

Sinnoh_Hearthome_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_HEARTHOME_GYM_T2, Sinnoh_Hearthome_Gym_EventScript_T2_Intro, Sinnoh_Hearthome_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Hearthome_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Hearthome_Gym_EventScript_T2_Intro::
	.string "O café acabou, a coragem não!$"

Sinnoh_Hearthome_Gym_EventScript_T2_Lose::
	.string "Agora acabaram os dois.$"

Sinnoh_Hearthome_Gym_EventScript_T2_After::
	.string "O próximo café é por sua conta.$"

Sinnoh_Hearthome_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Sinnoh_Hearthome_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Sinnoh_Hearthome_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_FANTINA
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_FANTINA, Sinnoh_Hearthome_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_SINNOH_GATE_ROTA209
	message Sinnoh_Hearthome_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GENGARITE
Sinnoh_Hearthome_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Hearthome_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_Gym_EventScript_Leader_Intro::
	.string "FANTINA: Oh là là! Un défi! Eu danço com\n"
	.string "os fantasmas, mon ami.\p"
	.string "Venha, a música já começou!$"

Sinnoh_Hearthome_Gym_EventScript_Leader_Lose::
	.string "FANTINA: Magnifique! Eu errei o passo.$"

Sinnoh_Hearthome_Gym_EventScript_Leader_After::
	.string "FANTINA: A INSÍGNIA RELÍQUIA é sua,\n"
	.string "très bien! Em VEILSTONE, tome cuidado\l"
	.string "com aqueles homens.$"

Sinnoh_Hearthome_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA RELÍQUIA\n"
	.string "de FANTINA!$"

