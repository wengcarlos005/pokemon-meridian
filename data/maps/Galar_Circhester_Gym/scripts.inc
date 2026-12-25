Galar_Circhester_Gym_MapScripts::
	.byte 0

Galar_Circhester_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_CIRCHESTER_GYM_T1, Galar_Circhester_Gym_EventScript_T1_Intro, Galar_Circhester_Gym_EventScript_T1_Lose
	msgbox Galar_Circhester_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Circhester_Gym_EventScript_T1_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Galar_Circhester_Gym_EventScript_T1_Lose::
	.string "Comeram demais, eu acho.$"

Galar_Circhester_Gym_EventScript_T1_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Galar_Circhester_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_CIRCHESTER_GYM_T2, Galar_Circhester_Gym_EventScript_T2_Intro, Galar_Circhester_Gym_EventScript_T2_Lose
	msgbox Galar_Circhester_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Circhester_Gym_EventScript_T2_Intro::
	.string "Eu nunca vi essa tática nos livros.$"

Galar_Circhester_Gym_EventScript_T2_Lose::
	.string "Vou ter que comprar outro livro.$"

Galar_Circhester_Gym_EventScript_T2_After::
	.string "Capítulo um: não subestime viajantes.$"

Galar_Circhester_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Galar_Circhester_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Galar_Circhester_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_GORDIE
	trainerbattle_no_intro TRAINER_GALAR_LEADER_GORDIE, Galar_Circhester_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_GALAR_GATE_ROTA9
	message Galar_Circhester_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_AERODACTYLITE
Galar_Circhester_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Circhester_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Circhester_Gym_EventScript_Leader_Intro::
	.string "GORDIE: Senhoras e senhores, a joia\n"
	.string "bruta do inverno: EU!\p"
	.string "Vou enterrar você numa avalanche de\n"
	.string "estilo!$"

Galar_Circhester_Gym_EventScript_Leader_Lose::
	.string "GORDIE: Lascou o meu brilho!$"

Galar_Circhester_Gym_EventScript_Leader_After::
	.string "GORDIE: A INSÍGNIA ROCHA! Liga para a\n"
	.string "minha mãe e conta que foi por pouco, tá?$"

Galar_Circhester_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ROCHA de\n"
	.string "GORDIE!$"

