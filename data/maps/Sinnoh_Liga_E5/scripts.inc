Sinnoh_Liga_E5_MapScripts::
	.byte 0

Sinnoh_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Sinnoh_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEAGUE_CYNTHIA
	trainerbattle_no_intro TRAINER_SINNOH_LEAGUE_CYNTHIA, Sinnoh_Liga_E5_EventScript_Master_Lose
	setflag FLAG_SINNOH_BEAT_E5
	msgbox Sinnoh_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_HallOfFame

Sinnoh_Liga_E5_EventScript_Master_Intro::
	.string "CYNTHIA: Você cruzou três regiões e\n"
	.string "parou diante de mim.\p"
	.string "Eu vi a EQUIPE GALÁCTICA cair pelas\n"
	.string "suas mãos. Vi os lagos se acalmarem.\p"
	.string "Agora quero ver só vocês. Sem mundo\n"
	.string "para salvar. Só uma batalha!$"

Sinnoh_Liga_E5_EventScript_Master_Lose::
	.string "CYNTHIA: É isso. É exatamente isso que\n"
	.string "eu procurava.$"

Sinnoh_Liga_E5_EventScript_Master_After::
	.string "CYNTHIA: SINNOH tem outro CAMPEÃO.\n"
	.string "Venha comigo.$"

