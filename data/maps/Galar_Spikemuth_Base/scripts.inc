Galar_Spikemuth_Base_MapScripts::
	.byte 0

Galar_Spikemuth_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_GALAR_GRUNT_1, Galar_Spikemuth_Base_EventScript_Grunt1_Intro, Galar_Spikemuth_Base_EventScript_Grunt1_Lose
	msgbox Galar_Spikemuth_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Galar_Spikemuth_Base_EventScript_Grunt1_Intro::
	.string "Horário de visita: nunca. Pelo futuro de\n"
	.string "GALAR!$"

Galar_Spikemuth_Base_EventScript_Grunt1_Lose::
	.string "Vou preencher um relatório.$"

Galar_Spikemuth_Base_EventScript_Grunt1_After::
	.string "O meu crachá não abre mais a porta. Será\n"
	.string "que é um aviso?$"

Galar_Spikemuth_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_GALAR_GRUNT_2, Galar_Spikemuth_Base_EventScript_Grunt2_Intro, Galar_Spikemuth_Base_EventScript_Grunt2_Lose
	msgbox Galar_Spikemuth_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Galar_Spikemuth_Base_EventScript_Grunt2_Intro::
	.string "O LEON está em reunião com o\n"
	.string "presidente. Vai demorar.$"

Galar_Spikemuth_Base_EventScript_Grunt2_Lose::
	.string "A reunião... acabou.$"

Galar_Spikemuth_Base_EventScript_Grunt2_After::
	.string "Eles gritavam lá dentro. O LEON nunca\n"
	.string "grita.$"

Galar_Spikemuth_Base_EventScript_Boss::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Galar_Spikemuth_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_BOSS, Galar_Spikemuth_Base_EventScript_Boss_Lose
	msgbox Galar_Spikemuth_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_GALAR_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_AGGRONITE
	release
	end

Galar_Spikemuth_Base_EventScript_Boss_Intro::
	.string "OLEANA: Eu sou OLEANA, vice-presidente.\n"
	.string "O LEON não vai a jantar nenhum hoje.\p"
	.string "O senhor ROSE precisa falar de um\n"
	.string "problema daqui a MIL anos. Quem\l"
	.string "interrompe, eu REMOVO!$"

Galar_Spikemuth_Base_EventScript_Boss_Lose::
	.string "OLEANA: O meu cabelo... O MEU PLANO!$"

Galar_Spikemuth_Base_EventScript_Boss_After::
	.string "OLEANA: ROSE: Ah, OLEANA. Deixe. O LEON e\n"
	.string "eu já terminamos de conversar.\p"
	.string "LEON: Desculpe o atraso! O presidente\n"
	.string "está preocupado com a energia, mas\l"
	.string "nada muda na final. Vá buscar a última\l"
	.string "INSÍGNIA!$"

