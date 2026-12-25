Galar_Stow_Gym_MapScripts::
	.byte 0

Galar_Stow_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_STOW_GYM_T1, Galar_Stow_Gym_EventScript_T1_Intro, Galar_Stow_Gym_EventScript_T1_Lose
	msgbox Galar_Stow_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Stow_Gym_EventScript_T1_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Galar_Stow_Gym_EventScript_T1_Lose::
	.string "É de verdade, sim.$"

Galar_Stow_Gym_EventScript_T1_After::
	.string "Cuide deles. Eles cuidam de você.$"

Galar_Stow_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_STOW_GYM_T2, Galar_Stow_Gym_EventScript_T2_Intro, Galar_Stow_Gym_EventScript_T2_Lose
	msgbox Galar_Stow_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Stow_Gym_EventScript_T2_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Galar_Stow_Gym_EventScript_T2_Lose::
	.string "Agora eu sei como você as ganhou.$"

Galar_Stow_Gym_EventScript_T2_After::
	.string "Vou atrás das minhas também.$"

Galar_Stow_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Galar_Stow_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Galar_Stow_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_BEA
	trainerbattle_no_intro TRAINER_GALAR_LEADER_BEA, Galar_Stow_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_GALAR_GATE_BOSQUE
	message Galar_Stow_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GALLADITE
Galar_Stow_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Stow_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Stow_Gym_EventScript_Leader_Intro::
	.string "BEA: ...\p"
	.string "Respire. Agora tente não cair.$"

Galar_Stow_Gym_EventScript_Leader_Lose::
	.string "BEA: ...Forte.$"

Galar_Stow_Gym_EventScript_Leader_After::
	.string "BEA: A INSÍGNIA LUTA. Você merece um\n"
	.string "doce. Quer dizer, eu não como doces.\l"
	.string "...Um só.$"

Galar_Stow_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA LUTA de\n"
	.string "BEA!$"

