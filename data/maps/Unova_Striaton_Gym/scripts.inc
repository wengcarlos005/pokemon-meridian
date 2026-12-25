Unova_Striaton_Gym_MapScripts::
	.byte 0

Unova_Striaton_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_STRIATON_GYM_T1, Unova_Striaton_Gym_EventScript_T1_Intro, Unova_Striaton_Gym_EventScript_T1_Lose
	msgbox Unova_Striaton_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Striaton_Gym_EventScript_T1_Intro::
	.string "Quero um retrato da minha vitória!$"

Unova_Striaton_Gym_EventScript_T1_Lose::
	.string "Pode apagar essa foto.$"

Unova_Striaton_Gym_EventScript_T1_After::
	.string "Fica a foto da amizade, então.$"

Unova_Striaton_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_STRIATON_GYM_T2, Unova_Striaton_Gym_EventScript_T2_Intro, Unova_Striaton_Gym_EventScript_T2_Lose
	msgbox Unova_Striaton_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Striaton_Gym_EventScript_T2_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Unova_Striaton_Gym_EventScript_T2_Lose::
	.string "E agora a batalha.$"

Unova_Striaton_Gym_EventScript_T2_After::
	.string "Se achar um chapéu, é meu.$"

Unova_Striaton_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Unova_Striaton_Gym_EventScript_Leader_Beaten
	msgbox Unova_Striaton_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_CILAN
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_CILAN, Unova_Striaton_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_UNOVA_GATE_ROTA3
	message Unova_Striaton_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCEPTILITE
Unova_Striaton_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Striaton_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Striaton_Gym_EventScript_Leader_Intro::
	.string "CILAN: Hoje o prato é batalha, com um\n"
	.string "toque de folha verde e um fundo de\l"
	.string "coragem.\p"
	.string "É hora da degustação!$"

Unova_Striaton_Gym_EventScript_Leader_Lose::
	.string "CILAN: Que sabor! Ardido no final.$"

Unova_Striaton_Gym_EventScript_Leader_After::
	.string "CILAN: A INSÍGNIA TRÍO vale pelos três\n"
	.string "irmãos. A LENORA adora visitas. E ossos.$"

Unova_Striaton_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA TRÍO de\n"
	.string "CILAN!$"

