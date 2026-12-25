Hisui_Ginkgo_Gym_MapScripts::
	.byte 0

Hisui_Ginkgo_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_GINKGO_GYM_T1, Hisui_Ginkgo_Gym_EventScript_T1_Intro, Hisui_Ginkgo_Gym_EventScript_T1_Lose
	msgbox Hisui_Ginkgo_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Ginkgo_Gym_EventScript_T1_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Hisui_Ginkgo_Gym_EventScript_T1_Lose::
	.string "É de verdade, sim.$"

Hisui_Ginkgo_Gym_EventScript_T1_After::
	.string "Cuide deles. Eles cuidam de você.$"

Hisui_Ginkgo_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_GINKGO_GYM_T2, Hisui_Ginkgo_Gym_EventScript_T2_Intro, Hisui_Ginkgo_Gym_EventScript_T2_Lose
	msgbox Hisui_Ginkgo_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Ginkgo_Gym_EventScript_T2_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Hisui_Ginkgo_Gym_EventScript_T2_Lose::
	.string "Coragem eu tive.$"

Hisui_Ginkgo_Gym_EventScript_T2_After::
	.string "Vou contar para ele que foi por pouco.$"

Hisui_Ginkgo_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Hisui_Ginkgo_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Hisui_Ginkgo_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_PALINA
	trainerbattle_no_intro TRAINER_HISUI_LEADER_PALINA, Hisui_Ginkgo_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_HISUI_GATE_GELO1
	message Hisui_Ginkgo_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_CHARIZARDITE_X
Hisui_Ginkgo_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Ginkgo_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Ginkgo_Gym_EventScript_Leader_Intro::
	.string "PALINA: O ARCANINE cresceu ontem e\n"
	.string "hoje carrega a ilha inteira nas costas.\p"
	.string "Ele ainda é um filhote para mim. Seja\n"
	.string "firme, mas seja gentil.$"

Hisui_Ginkgo_Gym_EventScript_Leader_Lose::
	.string "PALINA: A chama dele... ficou calma.$"

Hisui_Ginkgo_Gym_EventScript_Leader_After::
	.string "PALINA: A PLACA DO FOGO. O ISCAN, meu\n"
	.string "amigo, disse que o mar também se\l"
	.string "acalmou. Obrigada.$"

Hisui_Ginkgo_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FOGO de\n"
	.string "PALINA!$"

