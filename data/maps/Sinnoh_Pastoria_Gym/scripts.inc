Sinnoh_Pastoria_Gym_MapScripts::
	.byte 0

Sinnoh_Pastoria_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_PASTORIA_GYM_T1, Sinnoh_Pastoria_Gym_EventScript_T1_Intro, Sinnoh_Pastoria_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Pastoria_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Pastoria_Gym_EventScript_T1_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Sinnoh_Pastoria_Gym_EventScript_T1_Lose::
	.string "Só não correm da derrota...$"

Sinnoh_Pastoria_Gym_EventScript_T1_After::
	.string "Tênis novos, bolhas novas.$"

Sinnoh_Pastoria_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_PASTORIA_GYM_T2, Sinnoh_Pastoria_Gym_EventScript_T2_Intro, Sinnoh_Pastoria_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Pastoria_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Pastoria_Gym_EventScript_T2_Intro::
	.string "Você tem cara de quem veio de longe!$"

Sinnoh_Pastoria_Gym_EventScript_T2_Lose::
	.string "De longe e muito forte!$"

Sinnoh_Pastoria_Gym_EventScript_T2_After::
	.string "Conta como é a comida de lá?$"

Sinnoh_Pastoria_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Sinnoh_Pastoria_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Sinnoh_Pastoria_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_CWAKE
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_CWAKE, Sinnoh_Pastoria_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	setflag FLAG_SINNOH_GATE_ROTA218
	message Sinnoh_Pastoria_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SWAMPERTITE
Sinnoh_Pastoria_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Pastoria_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Pastoria_Gym_EventScript_Leader_Intro::
	.string "C. WAKE: Ouça bem! O meu ringue é o mar, e\n"
	.string "a plateia é a tempestade!\p"
	.string "WAAAAKE vai jogar você na maré!$"

Sinnoh_Pastoria_Gym_EventScript_Leader_Lose::
	.string "C. WAKE: O gongo soou! Que luta!$"

Sinnoh_Pastoria_Gym_EventScript_Leader_After::
	.string "C. WAKE: GWAHAHA! A INSÍGNIA DO BREJO é\n"
	.string "sua. Volte com mais força, e eu volto\l"
	.string "com mais ONDAS!$"

Sinnoh_Pastoria_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA BREJO de C.\n"
	.string "WAKE!$"

