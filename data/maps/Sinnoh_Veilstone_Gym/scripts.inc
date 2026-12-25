Sinnoh_Veilstone_Gym_MapScripts::
	.byte 0

Sinnoh_Veilstone_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_VEILSTONE_GYM_T1, Sinnoh_Veilstone_Gym_EventScript_T1_Intro, Sinnoh_Veilstone_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Veilstone_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Veilstone_Gym_EventScript_T1_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Sinnoh_Veilstone_Gym_EventScript_T1_Lose::
	.string "Ficou nublado de repente.$"

Sinnoh_Veilstone_Gym_EventScript_T1_After::
	.string "Amanhã faz sol outra vez.$"

Sinnoh_Veilstone_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_VEILSTONE_GYM_T2, Sinnoh_Veilstone_Gym_EventScript_T2_Intro, Sinnoh_Veilstone_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Veilstone_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Veilstone_Gym_EventScript_T2_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Sinnoh_Veilstone_Gym_EventScript_T2_Lose::
	.string "O eco nunca me venceu.$"

Sinnoh_Veilstone_Gym_EventScript_T2_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Sinnoh_Veilstone_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Sinnoh_Veilstone_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Sinnoh_Veilstone_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_MAYLENE
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_MAYLENE, Sinnoh_Veilstone_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_SINNOH_GATE_ROTA214
	message Sinnoh_Veilstone_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_LUCARIONITE
Sinnoh_Veilstone_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Veilstone_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Veilstone_Gym_EventScript_Leader_Intro::
	.string "MAYLENE: Eu me tornei LÍDER e nem sei\n"
	.string "bem como. Só treinei muito.\p"
	.string "Por favor, lute comigo de verdade!$"

Sinnoh_Veilstone_Gym_EventScript_Leader_Lose::
	.string "MAYLENE: Eu admito. Você é forte demais.$"

Sinnoh_Veilstone_Gym_EventScript_Leader_After::
	.string "MAYLENE: Leve a INSÍGNIA. A EQUIPE\n"
	.string "GALÁCTICA fechou a estrada do sul. Só\l"
	.string "você pode abrir.$"

Sinnoh_Veilstone_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "PARALELEPÍPEDO de MAYLENE!$"

