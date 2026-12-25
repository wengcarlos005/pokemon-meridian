Paldea_Levincia_Gym_MapScripts::
	.byte 0

Paldea_Levincia_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_LEVINCIA_GYM_T1, Paldea_Levincia_Gym_EventScript_T1_Intro, Paldea_Levincia_Gym_EventScript_T1_Lose
	msgbox Paldea_Levincia_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Levincia_Gym_EventScript_T1_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Paldea_Levincia_Gym_EventScript_T1_Lose::
	.string "Que palavras duras!$"

Paldea_Levincia_Gym_EventScript_T1_After::
	.string "Obrigado pela força. Literalmente.$"

Paldea_Levincia_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_LEVINCIA_GYM_T2, Paldea_Levincia_Gym_EventScript_T2_Intro, Paldea_Levincia_Gym_EventScript_T2_Lose
	msgbox Paldea_Levincia_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Levincia_Gym_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Paldea_Levincia_Gym_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Paldea_Levincia_Gym_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Paldea_Levincia_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Paldea_Levincia_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Paldea_Levincia_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_IONO
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_IONO, Paldea_Levincia_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_PALDEA_GATE_OESTE1
	message Paldea_Levincia_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MANECTITE
Paldea_Levincia_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Levincia_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Levincia_Gym_EventScript_Leader_Intro::
	.string "IONO: Olá, olá, mundo! Aqui é a sua IONO!\n"
	.string "Hoje tem COLAB com visitante\l"
	.string "misterioso!\p"
	.string "Aperta o sininho, porque vai dar CHOQUE!$"

Paldea_Levincia_Gym_EventScript_Leader_Lose::
	.string "IONO: Bugou! A sua IONO bugou!$"

Paldea_Levincia_Gym_EventScript_Leader_After::
	.string "IONO: Pico de audiência! A INSÍGNIA\n"
	.string "ELÉTRICA é sua. Marca a gente!$"

Paldea_Levincia_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ELÉTRICA\n"
	.string "de IONO!$"

