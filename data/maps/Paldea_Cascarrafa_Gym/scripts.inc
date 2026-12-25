Paldea_Cascarrafa_Gym_MapScripts::
	.byte 0

Paldea_Cascarrafa_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_CASCARRAFA_GYM_T1, Paldea_Cascarrafa_Gym_EventScript_T1_Intro, Paldea_Cascarrafa_Gym_EventScript_T1_Lose
	msgbox Paldea_Cascarrafa_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cascarrafa_Gym_EventScript_T1_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Paldea_Cascarrafa_Gym_EventScript_T1_Lose::
	.string "Era só uma pedra.$"

Paldea_Cascarrafa_Gym_EventScript_T1_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Paldea_Cascarrafa_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_CASCARRAFA_GYM_T2, Paldea_Cascarrafa_Gym_EventScript_T2_Intro, Paldea_Cascarrafa_Gym_EventScript_T2_Lose
	msgbox Paldea_Cascarrafa_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cascarrafa_Gym_EventScript_T2_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Paldea_Cascarrafa_Gym_EventScript_T2_Lose::
	.string "É bonito e bate forte!$"

Paldea_Cascarrafa_Gym_EventScript_T2_After::
	.string "Posso só fazer um carinho nele?$"

Paldea_Cascarrafa_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Paldea_Cascarrafa_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Paldea_Cascarrafa_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_KOFU
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_KOFU, Paldea_Cascarrafa_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_PALDEA_GATE_OESTE2
	message Paldea_Cascarrafa_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SWAMPERTITE
Paldea_Cascarrafa_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Cascarrafa_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Cascarrafa_Gym_EventScript_Leader_Intro::
	.string "KOFU: Hahaha! Você achou a minha\n"
	.string "carteira? Não? Então paga lutando!\p"
	.string "Peixe fresco na chapa!$"

Paldea_Cascarrafa_Gym_EventScript_Leader_Lose::
	.string "KOFU: Fui servido!$"

Paldea_Cascarrafa_Gym_EventScript_Leader_After::
	.string "KOFU: Hahaha! A INSÍGNIA ÁGUA é por\n"
	.string "conta da casa. E a casa é minha! ...Cadê\l"
	.string "a minha carteira?$"

Paldea_Cascarrafa_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ÁGUA de\n"
	.string "KOFU!$"

