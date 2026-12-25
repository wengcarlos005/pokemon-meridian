Hisui_Jubileu_Gym_MapScripts::
	.byte 0

Hisui_Jubileu_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_JUBILEU_GYM_T1, Hisui_Jubileu_Gym_EventScript_T1_Intro, Hisui_Jubileu_Gym_EventScript_T1_Lose
	msgbox Hisui_Jubileu_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Jubileu_Gym_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Hisui_Jubileu_Gym_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Hisui_Jubileu_Gym_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Hisui_Jubileu_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_JUBILEU_GYM_T2, Hisui_Jubileu_Gym_EventScript_T2_Intro, Hisui_Jubileu_Gym_EventScript_T2_Lose
	msgbox Hisui_Jubileu_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Jubileu_Gym_EventScript_T2_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Hisui_Jubileu_Gym_EventScript_T2_Lose::
	.string "Era uma POKé BALL. Seis.$"

Hisui_Jubileu_Gym_EventScript_T2_After::
	.string "Eu devia contar antes de falar.$"

Hisui_Jubileu_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Hisui_Jubileu_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Hisui_Jubileu_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_KAMADO
	trainerbattle_no_intro TRAINER_HISUI_LEADER_KAMADO, Hisui_Jubileu_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_HISUI_GATE_CORONET2
	message Hisui_Jubileu_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GARCHOMPITE
Hisui_Jubileu_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Jubileu_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Jubileu_Gym_EventScript_Leader_Intro::
	.string "KAMADO: Eu expulsei você por medo. Um\n"
	.string "líder que tem medo ainda é um líder, mas\l"
	.string "pior.\p"
	.string "Quero ver com os meus olhos quem salvou\n"
	.string "a minha vila!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Hisui_Jubileu_Gym_EventScript_Leader_Lose::
	.string "KAMADO: Agora eu durmo em paz.$"

Hisui_Jubileu_Gym_EventScript_Leader_After::
	.string "KAMADO: A PLACA DA GALÁXIA. São oito.\n"
	.string "Suba ao TEMPLO. E volte. Isto é uma\l"
	.string "ordem... e um pedido.$"

Hisui_Jubileu_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA GALÁXIA de\n"
	.string "KAMADO!$"

