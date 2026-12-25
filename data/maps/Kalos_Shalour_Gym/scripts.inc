Kalos_Shalour_Gym_MapScripts::
	.byte 0

Kalos_Shalour_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_SHALOUR_GYM_T1, Kalos_Shalour_Gym_EventScript_T1_Intro, Kalos_Shalour_Gym_EventScript_T1_Lose
	msgbox Kalos_Shalour_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Shalour_Gym_EventScript_T1_Intro::
	.string "Esta trilha só tem gente forte.$"

Kalos_Shalour_Gym_EventScript_T1_Lose::
	.string "E você é uma delas.$"

Kalos_Shalour_Gym_EventScript_T1_After::
	.string "Depois daqui fica ainda mais difícil.$"

Kalos_Shalour_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_SHALOUR_GYM_T2, Kalos_Shalour_Gym_EventScript_T2_Intro, Kalos_Shalour_Gym_EventScript_T2_Lose
	msgbox Kalos_Shalour_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Shalour_Gym_EventScript_T2_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Kalos_Shalour_Gym_EventScript_T2_Lose::
	.string "E agora a batalha.$"

Kalos_Shalour_Gym_EventScript_T2_After::
	.string "Se achar um chapéu, é meu.$"

Kalos_Shalour_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Kalos_Shalour_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Kalos_Shalour_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_KORRINA
	trainerbattle_no_intro TRAINER_KALOS_LEADER_KORRINA, Kalos_Shalour_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_KALOS_GATE_ROTA12
	message Kalos_Shalour_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MEDICHAMITE
Kalos_Shalour_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Shalour_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Shalour_Gym_EventScript_Leader_Intro::
	.string "KORRINA: LUCARIO e eu ouvimos você\n"
	.string "chegar pela aura!\p"
	.string "Sobre rodas, sem freio! VAMOS!$"

Kalos_Shalour_Gym_EventScript_Leader_Lose::
	.string "KORRINA: Derrapei feio! Que demais!$"

Kalos_Shalour_Gym_EventScript_Leader_After::
	.string "KORRINA: A INSÍGNIA DA LUTA! E olhe: a\n"
	.string "sua MEGAEVOLUÇÃO tem alma. Siga pela\l"
	.string "costa.$"

Kalos_Shalour_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA LUTA de\n"
	.string "KORRINA!$"

