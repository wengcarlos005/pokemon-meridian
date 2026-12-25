Paldea_Montenevera_Gym_MapScripts::
	.byte 0

Paldea_Montenevera_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_MONTENEVERA_GYM_T1, Paldea_Montenevera_Gym_EventScript_T1_Intro, Paldea_Montenevera_Gym_EventScript_T1_Lose
	msgbox Paldea_Montenevera_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Montenevera_Gym_EventScript_T1_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Paldea_Montenevera_Gym_EventScript_T1_Lose::
	.string "Coragem eu tive.$"

Paldea_Montenevera_Gym_EventScript_T1_After::
	.string "Vou contar para ele que foi por pouco.$"

Paldea_Montenevera_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_MONTENEVERA_GYM_T2, Paldea_Montenevera_Gym_EventScript_T2_Intro, Paldea_Montenevera_Gym_EventScript_T2_Lose
	msgbox Paldea_Montenevera_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Montenevera_Gym_EventScript_T2_Intro::
	.string "Eu nunca vi essa tática nos livros.$"

Paldea_Montenevera_Gym_EventScript_T2_Lose::
	.string "Vou ter que comprar outro livro.$"

Paldea_Montenevera_Gym_EventScript_T2_After::
	.string "Capítulo um: não subestime viajantes.$"

Paldea_Montenevera_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Paldea_Montenevera_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Paldea_Montenevera_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_RYME
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_RYME, Paldea_Montenevera_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_PALDEA_GATE_SUL6
	message Paldea_Montenevera_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_BANETTITE
Paldea_Montenevera_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Montenevera_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Montenevera_Gym_EventScript_Leader_Intro::
	.string "RYME: Aumenta esse som que a noite é\n"
	.string "fria!\p"
	.string "Quem chega vivo hoje perde a rima... e a\n"
	.string "energia!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Paldea_Montenevera_Gym_EventScript_Leader_Lose::
	.string "RYME: Bis! A plateia quer BIS!$"

Paldea_Montenevera_Gym_EventScript_Leader_After::
	.string "RYME: A INSÍGNIA FANTASMA. O meu irmão\n"
	.string "LARRY diz oi. Ele não disse, mas eu sei.$"

Paldea_Montenevera_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FANTASMA\n"
	.string "de RYME!$"

