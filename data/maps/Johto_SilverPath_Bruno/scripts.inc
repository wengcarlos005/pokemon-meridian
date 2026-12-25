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
	.string "Ainda treino até o limite, porque\n"
	.string "acredito no nosso potencial.\p"
	.string "Hu-hah!$"

Johto_SilverPath_Bruno_EventScript_BRUNO_Lose::
	.string "Por quê? Como pudemos perder?$"

Johto_SilverPath_Bruno_EventScript_BRUNO_After::
	.string "Perdi, então não tenho o direito de\n"
	.string "falar. Vá enfrentar o seu desafio!$"

