Galar_Wyndon_E2_MapScripts::
	.byte 0

Galar_Wyndon_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Galar_Wyndon_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEAGUE_BEDE
	trainerbattle_no_intro TRAINER_GALAR_LEAGUE_BEDE, Galar_Wyndon_E2_EventScript_Master_Lose
	setflag FLAG_GALAR_BEAT_E2
	msgbox Galar_Wyndon_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_GALAR_WYNDON_E3, 6, 18
	waitstate
	release
	end

Galar_Wyndon_E2_EventScript_Master_Intro::
	.string "BEDE: O presidente me descartou. A OPAL\n"
	.string "me pintou de cor-de-rosa.\p"
	.string "Resultado: agora eu sou insuportável E\n"
	.string "elegante.$"

Galar_Wyndon_E2_EventScript_Master_Lose::
	.string "BEDE: Que... falta de cor.$"

Galar_Wyndon_E2_EventScript_Master_After::
	.string "BEDE: Vá. A OPAL diria que você tem\n"
	.string "bastante rosa.$"

