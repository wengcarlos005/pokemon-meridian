Unova_Nimbasa_Gym_MapScripts::
	.byte 0

Unova_Nimbasa_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_NIMBASA_GYM_T1, Unova_Nimbasa_Gym_EventScript_T1_Intro, Unova_Nimbasa_Gym_EventScript_T1_Lose
	msgbox Unova_Nimbasa_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Nimbasa_Gym_EventScript_T1_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Unova_Nimbasa_Gym_EventScript_T1_Lose::
	.string "O eco nunca me venceu.$"

Unova_Nimbasa_Gym_EventScript_T1_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Unova_Nimbasa_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_NIMBASA_GYM_T2, Unova_Nimbasa_Gym_EventScript_T2_Intro, Unova_Nimbasa_Gym_EventScript_T2_Lose
	msgbox Unova_Nimbasa_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Nimbasa_Gym_EventScript_T2_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Unova_Nimbasa_Gym_EventScript_T2_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Unova_Nimbasa_Gym_EventScript_T2_After::
	.string "Fica mais um pouquinho?$"

Unova_Nimbasa_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Unova_Nimbasa_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Unova_Nimbasa_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_ELESA
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_ELESA, Unova_Nimbasa_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_UNOVA_GATE_ROTA5
	message Unova_Nimbasa_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_AMPHAROSITE
Unova_Nimbasa_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Nimbasa_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Nimbasa_Gym_EventScript_Leader_Intro::
	.string "ELESA: Eu quero ver estrelas. Eu quero a\n"
	.string "vertigem da passarela!\p"
	.string "Me deixe tonta!$"

Unova_Nimbasa_Gym_EventScript_Leader_Lose::
	.string "ELESA: O meu POKéMON desmaiou com\n"
	.string "estilo.$"

Unova_Nimbasa_Gym_EventScript_Leader_After::
	.string "ELESA: Você brilha com luz própria. A\n"
	.string "INSÍGNIA DO RAIO é sua. A ponte\l"
	.string "levadiça vai baixar para você.$"

Unova_Nimbasa_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA RAIO de\n"
	.string "ELESA!$"

