Johto_SilverPath_Bruno_MapScripts::
	.byte 0

Johto_SilverPath_Bruno_EventScript_BRUNO::
	lock
	faceplayer
	msgbox Johto_SilverPath_Bruno_EventScript_BRUNO_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_BRUNO
	trainerbattle_no_intro TRAINER_JOHTO_BRUNO, Johto_SilverPath_Bruno_EventScript_BRUNO_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_BRUNO
	msgbox Johto_SilverPath_Bruno_EventScript_BRUNO_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_JOHTO_SILVER_PATH_KAREN, 6, 12
	waitstate
	release
	end

Johto_SilverPath_Bruno_EventScript_BRUNO_Intro::
	.string "I still train to the extreme, because\n"
	.string "I believe in our potential.\p"
	.string "Hoo hah!$"

Johto_SilverPath_Bruno_EventScript_BRUNO_Lose::
	.string "Why? How could we lose?$"

Johto_SilverPath_Bruno_EventScript_BRUNO_After::
	.string "Having lost, I have no right to say\n"
	.string "anything. Go face your challenge!$"

