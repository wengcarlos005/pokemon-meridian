Galar_Hulbury_Gym_MapScripts::
	.byte 0

Galar_Hulbury_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_HULBURY_GYM_T1, Galar_Hulbury_Gym_EventScript_T1_Intro, Galar_Hulbury_Gym_EventScript_T1_Lose
	msgbox Galar_Hulbury_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Hulbury_Gym_EventScript_T1_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Galar_Hulbury_Gym_EventScript_T1_Lose::
	.string "Eles vão saber agora...$"

Galar_Hulbury_Gym_EventScript_T1_After::
	.string "Não conta para eles, por favor!$"

Galar_Hulbury_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_HULBURY_GYM_T2, Galar_Hulbury_Gym_EventScript_T2_Intro, Galar_Hulbury_Gym_EventScript_T2_Lose
	msgbox Galar_Hulbury_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Hulbury_Gym_EventScript_T2_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Galar_Hulbury_Gym_EventScript_T2_Lose::
	.string "Agora estão com saudade da cama.$"

Galar_Hulbury_Gym_EventScript_T2_After::
	.string "Eles gostaram de você. Eu também.$"

Galar_Hulbury_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Galar_Hulbury_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Galar_Hulbury_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_NESSA
	trainerbattle_no_intro TRAINER_GALAR_LEADER_NESSA, Galar_Hulbury_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	message Galar_Hulbury_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GYARADOSITE
Galar_Hulbury_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Hulbury_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Hulbury_Gym_EventScript_Leader_Intro::
	.string "NESSA: A maré subiu só para ver você.\p"
	.string "Não importa a sua estratégia: eu vou\n"
	.string "LEVAR tudo!$"

Galar_Hulbury_Gym_EventScript_Leader_Lose::
	.string "NESSA: Fui varrida pela minha própria\n"
	.string "onda.$"

Galar_Hulbury_Gym_EventScript_Leader_After::
	.string "NESSA: A INSÍGNIA ÁGUA é sua. O KABU, em\n"
	.string "MOTOSTOKE, já está aquecendo.$"

Galar_Hulbury_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ÁGUA de\n"
	.string "NESSA!$"

