Alola_Seafolk_Gym_MapScripts::
	.byte 0

Alola_Seafolk_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_SEAFOLK_GYM_T1, Alola_Seafolk_Gym_EventScript_T1_Intro, Alola_Seafolk_Gym_EventScript_T1_Lose
	msgbox Alola_Seafolk_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Seafolk_Gym_EventScript_T1_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Alola_Seafolk_Gym_EventScript_T1_Lose::
	.string "Ele não contou que era você.$"

Alola_Seafolk_Gym_EventScript_T1_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Alola_Seafolk_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_SEAFOLK_GYM_T2, Alola_Seafolk_Gym_EventScript_T2_Intro, Alola_Seafolk_Gym_EventScript_T2_Lose
	msgbox Alola_Seafolk_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Seafolk_Gym_EventScript_T2_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Alola_Seafolk_Gym_EventScript_T2_Lose::
	.string "Hoje nada dá certo.$"

Alola_Seafolk_Gym_EventScript_T2_After::
	.string "Pelo menos a paisagem é linda.$"

Alola_Seafolk_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Alola_Seafolk_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Alola_Seafolk_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_HAPU
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_HAPU, Alola_Seafolk_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_ALOLA_GATE_CANION
	message Alola_Seafolk_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_CAMERUPTITE
Alola_Seafolk_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Seafolk_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Seafolk_Gym_EventScript_Leader_Intro::
	.string "HAPU: Hum. Eu sou a HAPU. O meu avô foi\n"
	.string "KAHUNA, e agora sou eu.\p"
	.string "A terra não corre. Ela espera e VENCE.\n"
	.string "Venha!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Alola_Seafolk_Gym_EventScript_Leader_Lose::
	.string "HAPU: Hum! O chão tremeu a seu favor.$"

Alola_Seafolk_Gym_EventScript_Leader_After::
	.string "HAPU: A GRANDE PROVA DE PONI é sua. O\n"
	.string "canião leva à montanha. O NANU deve\l"
	.string "estar dormindo lá.$"

Alola_Seafolk_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PONI de\n"
	.string "HAPU!$"

