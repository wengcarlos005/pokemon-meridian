Paldea_Cortondo_Gym_MapScripts::
	.byte 0

Paldea_Cortondo_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_CORTONDO_GYM_T1, Paldea_Cortondo_Gym_EventScript_T1_Intro, Paldea_Cortondo_Gym_EventScript_T1_Lose
	msgbox Paldea_Cortondo_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cortondo_Gym_EventScript_T1_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Paldea_Cortondo_Gym_EventScript_T1_Lose::
	.string "Então conta mesmo assim?$"

Paldea_Cortondo_Gym_EventScript_T1_After::
	.string "Amizade? Só isso? Uau.$"

Paldea_Cortondo_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_CORTONDO_GYM_T2, Paldea_Cortondo_Gym_EventScript_T2_Intro, Paldea_Cortondo_Gym_EventScript_T2_Lose
	msgbox Paldea_Cortondo_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cortondo_Gym_EventScript_T2_Intro::
	.string "O café acabou, a coragem não!$"

Paldea_Cortondo_Gym_EventScript_T2_Lose::
	.string "Agora acabaram os dois.$"

Paldea_Cortondo_Gym_EventScript_T2_After::
	.string "O próximo café é por sua conta.$"

Paldea_Cortondo_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Paldea_Cortondo_Gym_EventScript_Leader_Beaten
	msgbox Paldea_Cortondo_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_KATY
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_KATY, Paldea_Cortondo_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_PALDEA_GATE_SUL3
	message Paldea_Cortondo_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCIZORITE
Paldea_Cortondo_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Cortondo_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Cortondo_Gym_EventScript_Leader_Intro::
	.string "KATY: Bem-vindo à doceria! O pedido de\n"
	.string "hoje é batalha com cobertura?\p"
	.string "Já vai sair, quentinha!$"

Paldea_Cortondo_Gym_EventScript_Leader_Lose::
	.string "KATY: Que gostinho de quero mais!$"

Paldea_Cortondo_Gym_EventScript_Leader_After::
	.string "KATY: A INSÍGNIA INSETO e uma torta de\n"
	.string "brinde. Volte sempre!$"

Paldea_Cortondo_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA INSETO de\n"
	.string "KATY!$"

