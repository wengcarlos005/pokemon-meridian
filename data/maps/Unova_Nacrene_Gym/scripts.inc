Unova_Nacrene_Gym_MapScripts::
	.byte 0

Unova_Nacrene_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_NACRENE_GYM_T1, Unova_Nacrene_Gym_EventScript_T1_Intro, Unova_Nacrene_Gym_EventScript_T1_Lose
	msgbox Unova_Nacrene_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Nacrene_Gym_EventScript_T1_Intro::
	.string "O silêncio daqui é bom para pensar... e\n"
	.string "lutar!$"

Unova_Nacrene_Gym_EventScript_T1_Lose::
	.string "Pensei pouco, lutei menos.$"

Unova_Nacrene_Gym_EventScript_T1_After::
	.string "Escute. Nem uma folha.$"

Unova_Nacrene_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_NACRENE_GYM_T2, Unova_Nacrene_Gym_EventScript_T2_Intro, Unova_Nacrene_Gym_EventScript_T2_Lose
	msgbox Unova_Nacrene_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Nacrene_Gym_EventScript_T2_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Unova_Nacrene_Gym_EventScript_T2_Lose::
	.string "A regra não falava em perder.$"

Unova_Nacrene_Gym_EventScript_T2_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Unova_Nacrene_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Unova_Nacrene_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Unova_Nacrene_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_LENORA
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_LENORA, Unova_Nacrene_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_UNOVA_GATE_PONTEFLECHA
	message Unova_Nacrene_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_LOPUNNITE
Unova_Nacrene_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Nacrene_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Nacrene_Gym_EventScript_Leader_Intro::
	.string "LENORA: Bem-vindo! Eu pesquiso ossos,\n"
	.string "pedras e treinadores.\p"
	.string "Deixa eu catalogar você!$"

Unova_Nacrene_Gym_EventScript_Leader_Lose::
	.string "LENORA: Que espécime formidável!$"

Unova_Nacrene_Gym_EventScript_Leader_After::
	.string "LENORA: A INSÍGNIA BASE vai para o seu\n"
	.string "acervo. Atravesse a ponte devagar. A\l"
	.string "vista é linda.$"

Unova_Nacrene_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA BASE de\n"
	.string "LENORA!$"

