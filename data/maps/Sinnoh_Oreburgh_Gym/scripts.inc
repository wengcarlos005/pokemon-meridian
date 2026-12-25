Sinnoh_Oreburgh_Gym_MapScripts::
	.byte 0

Sinnoh_Oreburgh_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_OREBURGH_GYM_T1, Sinnoh_Oreburgh_Gym_EventScript_T1_Intro, Sinnoh_Oreburgh_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Oreburgh_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Oreburgh_Gym_EventScript_T1_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Sinnoh_Oreburgh_Gym_EventScript_T1_Lose::
	.string "Era só uma pedra.$"

Sinnoh_Oreburgh_Gym_EventScript_T1_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Sinnoh_Oreburgh_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_OREBURGH_GYM_T2, Sinnoh_Oreburgh_Gym_EventScript_T2_Intro, Sinnoh_Oreburgh_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Oreburgh_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Oreburgh_Gym_EventScript_T2_Intro::
	.string "Não me subestime, eu li o manual inteiro!$"

Sinnoh_Oreburgh_Gym_EventScript_T2_Lose::
	.string "O manual não tinha você.$"

Sinnoh_Oreburgh_Gym_EventScript_T2_After::
	.string "Vou escrever um capítulo novo.$"

Sinnoh_Oreburgh_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Sinnoh_Oreburgh_Gym_EventScript_Leader_Beaten
	msgbox Sinnoh_Oreburgh_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_ROARK
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_ROARK, Sinnoh_Oreburgh_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_SINNOH_GATE_ROTA204
	message Sinnoh_Oreburgh_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_AERODACTYLITE
Sinnoh_Oreburgh_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Oreburgh_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Oreburgh_Gym_EventScript_Leader_Intro::
	.string "ROARK: Bem-vindo à minha mina! Eu levo\n"
	.string "os meus POKéMON aonde a luz não chega.\p"
	.string "Vamos ver se você brilha no escuro!$"

Sinnoh_Oreburgh_Gym_EventScript_Leader_Lose::
	.string "ROARK: Q-quê? Vocês me soterraram!$"

Sinnoh_Oreburgh_Gym_EventScript_Leader_After::
	.string "ROARK: A INSÍGNIA DO CARVÃO é sua. A\n"
	.string "GARDENIA, em ETERNA, vai ser outra\l"
	.string "história.$"

Sinnoh_Oreburgh_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA CARVÃO de\n"
	.string "ROARK!$"

