Galar_Wyndon_E3_MapScripts::
	.byte 0

Galar_Wyndon_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Galar_Wyndon_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEAGUE_HOP
	trainerbattle_no_intro TRAINER_GALAR_LEAGUE_HOP, Galar_Wyndon_E3_EventScript_Master_Lose
	setflag FLAG_GALAR_BEAT_E3
	msgbox Galar_Wyndon_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_GALAR_WYNDON_E4, 6, 11
	waitstate
	release
	end

Galar_Wyndon_E3_EventScript_Master_Intro::
	.string "HOP: O meu irmão é o LEON! Eu cresci\n"
	.string "achando que só dava para ser ele.\p"
	.string "Hoje eu luto como HOP. Olha só!$"

Galar_Wyndon_E3_EventScript_Master_Lose::
	.string "HOP: Eu gosto deste HOP aqui!$"

Galar_Wyndon_E3_EventScript_Master_After::
	.string "HOP: Vai lá e dá a melhor luta da vida\n"
	.string "dele!$"

