Johto_Mahogany_Gym_MapScripts::
	.byte 0

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1::
	trainerbattle_single TRAINER_JOHTO_MAHOGANY_GYM_1, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Intro, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Lose
	msgbox Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2::
	trainerbattle_single TRAINER_JOHTO_MAHOGANY_GYM_2, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Intro, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Lose
	msgbox Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Mahogany_Gym_EventScript_PRYCE::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Johto_Mahogany_Gym_EventScript_PRYCE_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 6, Johto_EventScript_NotYet
	msgbox Johto_Mahogany_Gym_EventScript_PRYCE_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_PRYCE
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE, Johto_Mahogany_Gym_EventScript_PRYCE_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_SAGA_JOHTO_GATE_MAHOGANY_E
	message Johto_Mahogany_Gym_EventScript_PRYCE_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GLALITITE
Johto_Mahogany_Gym_EventScript_PRYCE_Beaten::
	msgbox Johto_Mahogany_Gym_EventScript_PRYCE_After, MSGBOX_DEFAULT
	release
	end

Johto_Mahogany_Gym_EventScript_PRYCE_Intro::
	.string "I have been with POKéMON since\n"
	.string "before you were born.\p"
	.string "I, the winter TRAINER, shall show\n"
	.string "you what experience means.$"

Johto_Mahogany_Gym_EventScript_PRYCE_Lose::
	.string "Ah, I am impressed by your prowess.$"

Johto_Mahogany_Gym_EventScript_PRYCE_After::
	.string "The lake wept, and I did nothing.\n"
	.string "Thank you for hurrying where I\p"
	.string "could not.$"

Johto_Mahogany_Gym_EventScript_PRYCE_Badge::
	.string "{PLAYER} received the GLACIERBADGE\n"
	.string "from PRYCE!$"

