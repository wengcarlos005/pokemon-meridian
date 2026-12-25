Paldea_Liga_E4_MapScripts::
	.byte 0

Paldea_Liga_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Paldea_Liga_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEAGUE_HASSEL
	trainerbattle_no_intro TRAINER_PALDEA_LEAGUE_HASSEL, Paldea_Liga_E4_EventScript_Master_Lose
	setflag FLAG_PALDEA_BEAT_E4
	msgbox Paldea_Liga_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_PALDEA_LIGA_E5, 6, 15
	waitstate
	release
	end

Paldea_Liga_E4_EventScript_Master_Intro::
	.string "HASSEL: Que olhar puro... snif... Perdão!\n"
	.string "Um professor de arte se comove.\p"
	.string "OS DRAGÕES TAMBÉM! RUGIDO!$"

Paldea_Liga_E4_EventScript_Master_Lose::
	.string "HASSEL: Buááá! Que obra-prima!$"

Paldea_Liga_E4_EventScript_Master_After::
	.string "HASSEL: Vá... snif... a diretora o espera.$"

