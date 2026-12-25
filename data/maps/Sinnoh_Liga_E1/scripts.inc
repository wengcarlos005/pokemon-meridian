Sinnoh_Liga_E1_MapScripts::
	.byte 0

Sinnoh_Liga_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	msgbox Sinnoh_Liga_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEAGUE_AARON
	trainerbattle_no_intro TRAINER_SINNOH_LEAGUE_AARON, Sinnoh_Liga_E1_EventScript_Master_Lose
	setflag FLAG_SINNOH_BEAT_E1
	msgbox Sinnoh_Liga_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_SINNOH_LIGA_E2, 11, 17
	waitstate
	release
	end

Sinnoh_Liga_E1_EventScript_Master_Intro::
	.string "AARON: Os insetos são belos e fortes. Eu\n"
	.string "provo as duas coisas!$"

Sinnoh_Liga_E1_EventScript_Master_Lose::
	.string "AARON: Eu me rendo aos seus POKéMON.$"

Sinnoh_Liga_E1_EventScript_Master_After::
	.string "AARON: Fique tranquilo: a próxima é uma\n"
	.string "senhora adorável. Adorável e terrível.$"

