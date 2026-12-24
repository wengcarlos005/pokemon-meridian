Johto_Goldenrod_Gym_MapScripts::
	.byte 0

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_GYM_1, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Intro, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Lose
	msgbox Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_GYM_2, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Intro, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Lose
	msgbox Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Goldenrod_Gym_EventScript_WHITNEY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Johto_Goldenrod_Gym_EventScript_WHITNEY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 2, Johto_EventScript_NotYet
	msgbox Johto_Goldenrod_Gym_EventScript_WHITNEY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_WHITNEY
	trainerbattle_no_intro TRAINER_JOHTO_WHITNEY, Johto_Goldenrod_Gym_EventScript_WHITNEY_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_SAGA_JOHTO_GATE_GOLDENROD_N
	message Johto_Goldenrod_Gym_EventScript_WHITNEY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_KANGASKHANITE
Johto_Goldenrod_Gym_EventScript_WHITNEY_Beaten::
	msgbox Johto_Goldenrod_Gym_EventScript_WHITNEY_After, MSGBOX_DEFAULT
	release
	end

Johto_Goldenrod_Gym_EventScript_WHITNEY_Intro::
	.string "Hi! I'm WHITNEY! Everyone was into\n"
	.string "POKéMON, so I got into it too!\p"
	.string "POKéMON are super cute! And I'm\n"
	.string "good!$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_Lose::
	.string "Sob… Waaaaah! You're mean!$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_After::
	.string "I'm not crying! …ECRUTEAK is up\n"
	.string "north. Tell MORTY I'm not crying.$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_Badge::
	.string "{PLAYER} received the PLAINBADGE\n"
	.string "from WHITNEY!$"

