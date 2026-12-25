Johto_SilverPath_Lance_MapScripts::
	.byte 0

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO::
	lock
	faceplayer
	msgbox Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_LANCE_JOHTO
	trainerbattle_no_intro TRAINER_JOHTO_LANCE_JOHTO, Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_LANCE
	msgbox Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_After, MSGBOX_DEFAULT
	closemessage
	goto Johto_EventScript_HallOfFame

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Intro::
	.string "Eu estava esperando por você.\p"
	.string "KANTO conhece o seu nome. HOENN\n"
	.string "conhece o seu nome. Eu queria ter\l"
	.string "certeza.\p"
	.string "Como CAMPEÃO de JOHTO, aceito o seu\n"
	.string "desafio!$"

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Lose::
	.string "…Acabou. Que sensação estranha. Não\n"
	.string "estou com raiva por ter perdido.$"

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_After::
	.string "Três regiões, e os MERIDIANOS ainda\n"
	.string "levam mais longe.$"

