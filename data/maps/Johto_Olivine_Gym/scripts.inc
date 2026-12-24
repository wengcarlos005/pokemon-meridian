Johto_Olivine_Gym_MapScripts::
	.byte 0

Johto_Olivine_Gym_EventScript_Olivine_Gym_1::
	trainerbattle_single TRAINER_JOHTO_OLIVINE_GYM_1, Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Intro, Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Lose
	msgbox Johto_Olivine_Gym_EventScript_Olivine_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2::
	trainerbattle_single TRAINER_JOHTO_OLIVINE_GYM_2, Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Intro, Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Lose
	msgbox Johto_Olivine_Gym_EventScript_Olivine_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Olivine_Gym_EventScript_JASMINE::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Johto_Olivine_Gym_EventScript_JASMINE_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 5, Johto_EventScript_NotYet
	msgbox Johto_Olivine_Gym_EventScript_JASMINE_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_JASMINE
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE, Johto_Olivine_Gym_EventScript_JASMINE_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_SAGA_JOHTO_GATE_ECRUTEAK_E
	message Johto_Olivine_Gym_EventScript_JASMINE_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_STEELIXITE
Johto_Olivine_Gym_EventScript_JASMINE_Beaten::
	msgbox Johto_Olivine_Gym_EventScript_JASMINE_After, MSGBOX_DEFAULT
	release
	end

Johto_Olivine_Gym_EventScript_JASMINE_Intro::
	.string "…I'm JASMINE. I use the clang!\n"
	.string "steel type.\p"
	.string "The light of our lighthouse never\n"
	.string "goes out. Neither will I.$"

Johto_Olivine_Gym_EventScript_JASMINE_Lose::
	.string "…You are better than me, in both\n"
	.string "skill and kindness.$"

Johto_Olivine_Gym_EventScript_JASMINE_After::
	.string "Um… I don't know how to say this,\n"
	.string "but good luck. East of ECRUTEAK…$"

Johto_Olivine_Gym_EventScript_JASMINE_Badge::
	.string "{PLAYER} received the MINERALBADGE\n"
	.string "from JASMINE!$"

