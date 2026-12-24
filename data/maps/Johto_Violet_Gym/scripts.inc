Johto_Violet_Gym_MapScripts::
	.byte 0

Johto_Violet_Gym_EventScript_Violet_Gym_1::
	trainerbattle_single TRAINER_JOHTO_VIOLET_GYM_1, Johto_Violet_Gym_EventScript_Violet_Gym_1_Intro, Johto_Violet_Gym_EventScript_Violet_Gym_1_Lose
	msgbox Johto_Violet_Gym_EventScript_Violet_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Violet_Gym_EventScript_Violet_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Violet_Gym_EventScript_Violet_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Violet_Gym_EventScript_Violet_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Violet_Gym_EventScript_Violet_Gym_2::
	trainerbattle_single TRAINER_JOHTO_VIOLET_GYM_2, Johto_Violet_Gym_EventScript_Violet_Gym_2_Intro, Johto_Violet_Gym_EventScript_Violet_Gym_2_Lose
	msgbox Johto_Violet_Gym_EventScript_Violet_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Violet_Gym_EventScript_Violet_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Violet_Gym_EventScript_Violet_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Violet_Gym_EventScript_Violet_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Violet_Gym_EventScript_FALKNER::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Johto_Violet_Gym_EventScript_FALKNER_Beaten
	msgbox Johto_Violet_Gym_EventScript_FALKNER_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_FALKNER
	trainerbattle_no_intro TRAINER_JOHTO_FALKNER, Johto_Violet_Gym_EventScript_FALKNER_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_SAGA_JOHTO_GATE_VIOLET_W
	message Johto_Violet_Gym_EventScript_FALKNER_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_PIDGEOTITE
Johto_Violet_Gym_EventScript_FALKNER_Beaten::
	msgbox Johto_Violet_Gym_EventScript_FALKNER_After, MSGBOX_DEFAULT
	release
	end

Johto_Violet_Gym_EventScript_FALKNER_Intro::
	.string "I'm FALKNER, of VIOLET CITY's GYM!\p"
	.string "They say a jolt clips any bird's\n"
	.string "wings. I won't allow such insults!$"

Johto_Violet_Gym_EventScript_FALKNER_Lose::
	.string "Dad's cherished birds… grounded?$"

Johto_Violet_Gym_EventScript_FALKNER_After::
	.string "The wind changed when you arrived.\n"
	.string "West is ROUTE 33. Go gracefully.$"

Johto_Violet_Gym_EventScript_FALKNER_Badge::
	.string "{PLAYER} received the ZEPHYRBADGE\n"
	.string "from FALKNER!$"

