Johto_SilverPath_Karen_MapScripts::
	.byte 0

Johto_SilverPath_Karen_EventScript_KAREN::
	lock
	faceplayer
	msgbox Johto_SilverPath_Karen_EventScript_KAREN_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_KAREN
	trainerbattle_no_intro TRAINER_JOHTO_KAREN, Johto_SilverPath_Karen_EventScript_KAREN_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_KAREN
	msgbox Johto_SilverPath_Karen_EventScript_KAREN_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_JOHTO_SILVER_PATH_LANCE, 6, 15
	waitstate
	release
	end

Johto_SilverPath_Karen_EventScript_KAREN_Intro::
	.string "Strong POKéMON. Weak POKéMON. That\n"
	.string "is only the selfish perception of\p"
	.string "people. Win with your favorites!$"

Johto_SilverPath_Karen_EventScript_KAREN_Lose::
	.string "You understand what's important.$"

Johto_SilverPath_Karen_EventScript_KAREN_After::
	.string "Go on. The CHAMPION is waiting.$"

