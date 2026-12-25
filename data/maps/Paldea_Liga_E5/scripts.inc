Paldea_Liga_E5_MapScripts::
	.byte 0

Paldea_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Paldea_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEAGUE_GEETA
	trainerbattle_no_intro TRAINER_PALDEA_LEAGUE_GEETA, Paldea_Liga_E5_EventScript_Master_Lose
	setflag FLAG_PALDEA_BEAT_E5
	msgbox Paldea_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Paldea_EventScript_HallOfFame

Paldea_Liga_E5_EventScript_Master_Intro::
	.string "GEETA: Sente-se. Brincadeira, fique de\n"
	.string "pé.\p"
	.string "Você venceu oito regiões, viu o fundo\n"
	.string "da CRATERA e voltou com todos os\l"
	.string "amigos.\p"
	.string "Eu só tenho uma pergunta, e ela não se\n"
	.string "responde com palavras. Lute!$"

Paldea_Liga_E5_EventScript_Master_Lose::
	.string "GEETA: Resposta correta.$"

Paldea_Liga_E5_EventScript_Master_After::
	.string "GEETA: Sou obrigada a dizer que estou...\n"
	.string "radiante. Venha comigo.$"

