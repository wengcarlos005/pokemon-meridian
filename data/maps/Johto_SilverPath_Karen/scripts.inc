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
	.string "POKéMON fortes. POKéMON fracos. Isso é\n"
	.string "só egoísmo das pessoas.\p"
	.string "Vença com os seus favoritos!$"

Johto_SilverPath_Karen_EventScript_KAREN_Lose::
	.string "Você entende o que importa.$"

Johto_SilverPath_Karen_EventScript_KAREN_After::
	.string "Vá. O CAMPEÃO está esperando.$"

