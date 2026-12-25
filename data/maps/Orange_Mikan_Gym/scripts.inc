Orange_Mikan_Gym_MapScripts::
	.byte 0

Orange_Mikan_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_MIKAN_GYM_T1, Orange_Mikan_Gym_EventScript_T1_Intro, Orange_Mikan_Gym_EventScript_T1_Lose
	msgbox Orange_Mikan_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Mikan_Gym_EventScript_T1_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Orange_Mikan_Gym_EventScript_T1_Lose::
	.string "Ela vai ficar sabendo disso.$"

Orange_Mikan_Gym_EventScript_T1_After::
	.string "Ela pediu para você visitar um dia.$"

Orange_Mikan_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_MIKAN_GYM_T2, Orange_Mikan_Gym_EventScript_T2_Intro, Orange_Mikan_Gym_EventScript_T2_Lose
	msgbox Orange_Mikan_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Mikan_Gym_EventScript_T2_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Orange_Mikan_Gym_EventScript_T2_Lose::
	.string "No desenho eu ganhava.$"

Orange_Mikan_Gym_EventScript_T2_After::
	.string "Vou borrar o final.$"

Orange_Mikan_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Orange_Mikan_Gym_EventScript_Leader_Beaten
	msgbox Orange_Mikan_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ORANGE_LEADER_CISSY
	trainerbattle_no_intro TRAINER_ORANGE_LEADER_CISSY, Orange_Mikan_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_ORANGE_GATE_TANGELO
	message Orange_Mikan_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_BLASTOISINITE
Orange_Mikan_Gym_EventScript_Leader_Beaten::
	msgbox Orange_Mikan_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Orange_Mikan_Gym_EventScript_Leader_Intro::
	.string "CISSY: Aqui não basta força. Quero ver\n"
	.string "pontaria e ritmo de onda!\p"
	.string "Pronto? Lá vem maré!$"

Orange_Mikan_Gym_EventScript_Leader_Lose::
	.string "CISSY: Uau! Você surfou por cima de mim!$"

Orange_Mikan_Gym_EventScript_Leader_After::
	.string "CISSY: Leve a INSÍGNIA OLHO DE CORAL. O\n"
	.string "DANNY vai fazer você suar... e depois\l"
	.string "congelar.$"

Orange_Mikan_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA OLHO DE\n"
	.string "CORAL de CISSY!$"

