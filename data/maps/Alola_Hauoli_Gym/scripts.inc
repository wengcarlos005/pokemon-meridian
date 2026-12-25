Alola_Hauoli_Gym_MapScripts::
	.byte 0

Alola_Hauoli_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_HAUOLI_GYM_T1, Alola_Hauoli_Gym_EventScript_T1_Intro, Alola_Hauoli_Gym_EventScript_T1_Lose
	msgbox Alola_Hauoli_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Hauoli_Gym_EventScript_T1_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Alola_Hauoli_Gym_EventScript_T1_Lose::
	.string "E agora a batalha.$"

Alola_Hauoli_Gym_EventScript_T1_After::
	.string "Se achar um chapéu, é meu.$"

Alola_Hauoli_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_HAUOLI_GYM_T2, Alola_Hauoli_Gym_EventScript_T2_Intro, Alola_Hauoli_Gym_EventScript_T2_Lose
	msgbox Alola_Hauoli_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Hauoli_Gym_EventScript_T2_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Alola_Hauoli_Gym_EventScript_T2_Lose::
	.string "Coragem eu tive.$"

Alola_Hauoli_Gym_EventScript_T2_After::
	.string "Vou contar para ele que foi por pouco.$"

Alola_Hauoli_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Alola_Hauoli_Gym_EventScript_Leader_Beaten
	msgbox Alola_Hauoli_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_ILIMA
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_ILIMA, Alola_Hauoli_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_ALOLA_GATE_ROTA2
	message Alola_Hauoli_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_KANGASKHANITE
Alola_Hauoli_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Hauoli_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Hauoli_Gym_EventScript_Leader_Intro::
	.string "ILIMA: ALOLA! Que alegria recebê-lo. A\n"
	.string "minha prova é simples e nada fácil.\p"
	.string "O TOTEM GUMSHOOS vai julgar você!$"

Alola_Hauoli_Gym_EventScript_Leader_Lose::
	.string "ILIMA: Que elegância na vitória!$"

Alola_Hauoli_Gym_EventScript_Leader_After::
	.string "ILIMA: O CARIMBO DE MELEMELE é seu. A\n"
	.string "LANA pesca em HEAHEA. Não acredite em\l"
	.string "tudo que ela diz.$"

Alola_Hauoli_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA MELEMELE\n"
	.string "de ILIMA!$"

