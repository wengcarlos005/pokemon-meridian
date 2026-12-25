Johto_SilverPath_Koga_MapScripts::
	.byte 0

Johto_SilverPath_Koga_EventScript_KOGA::
	lock
	faceplayer
	msgbox Johto_SilverPath_Koga_EventScript_KOGA_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_KOGA
	trainerbattle_no_intro TRAINER_JOHTO_KOGA, Johto_SilverPath_Koga_EventScript_KOGA_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_KOGA
	msgbox Johto_SilverPath_Koga_EventScript_KOGA_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_JOHTO_SILVER_PATH_BRUNO, 6, 15
	waitstate
	release
	end

Johto_SilverPath_Koga_EventScript_KOGA_Intro::
	.string "Fuahahaha! Nos vemos de novo, criança\n"
	.string "de KANTO. FUCHSIA foi uma lição.\p"
	.string "Esta é a prova!$"

Johto_SilverPath_Koga_EventScript_KOGA_Lose::
	.string "Ah! Você provou o seu valor!$"

Johto_SilverPath_Koga_EventScript_KOGA_After::
	.string "Vá para a próxima sala. Ponha as suas\n"
	.string "habilidades à prova!$"

