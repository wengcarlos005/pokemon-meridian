Unova_Castelia_Gym_MapScripts::
	.byte 0

Unova_Castelia_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_CASTELIA_GYM_T1, Unova_Castelia_Gym_EventScript_T1_Intro, Unova_Castelia_Gym_EventScript_T1_Lose
	msgbox Unova_Castelia_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Gym_EventScript_T1_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Unova_Castelia_Gym_EventScript_T1_Lose::
	.string "Aguenta e sobra.$"

Unova_Castelia_Gym_EventScript_T1_After::
	.string "Bebe água e não corre na descida.$"

Unova_Castelia_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_CASTELIA_GYM_T2, Unova_Castelia_Gym_EventScript_T2_Intro, Unova_Castelia_Gym_EventScript_T2_Lose
	msgbox Unova_Castelia_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Gym_EventScript_T2_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Unova_Castelia_Gym_EventScript_T2_Lose::
	.string "Era uma POKé BALL. Seis.$"

Unova_Castelia_Gym_EventScript_T2_After::
	.string "Eu devia contar antes de falar.$"

Unova_Castelia_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Unova_Castelia_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Unova_Castelia_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_BURGH
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_BURGH, Unova_Castelia_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	message Unova_Castelia_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_PINSIRITE
Unova_Castelia_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Castelia_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_Gym_EventScript_Leader_Intro::
	.string "BURGH: Hmm! Você tem uma aura\n"
	.string "verde-limão.\p"
	.string "A minha inspiração acordou. Vamos\n"
	.string "pintar esta batalha!$"

Unova_Castelia_Gym_EventScript_Leader_Lose::
	.string "BURGH: Que obra! E eu sou a moldura.$"

Unova_Castelia_Gym_EventScript_Leader_After::
	.string "BURGH: A INSÍGNIA INSETO é sua. A\n"
	.string "EQUIPE PLASMA tomou um prédio nosso e\l"
	.string "fechou a saída norte. Que cor feia.$"

Unova_Castelia_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA INSETO de\n"
	.string "BURGH!$"

