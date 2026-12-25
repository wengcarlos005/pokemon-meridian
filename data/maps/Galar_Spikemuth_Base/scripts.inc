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
	.string "O presidente não recebe crianças. Saia.\n"
	.string "AGORA.$"

Galar_Spikemuth_Base_EventScript_Grunt2_Lose::
	.string "O meu cabelo... O MEU PLANO!$"

Galar_Spikemuth_Base_EventScript_Grunt2_After::
	.string "Ele... ele só quer ajudar. Por favor,\n"
	.string "pare-o.$"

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
	.string "ROSE: Daqui a mil anos, GALAR ficará sem\n"
	.string "energia. MIL anos! Eu não posso esperar\l"
	.string "nem um dia.\p"
	.string "Acordei a NOITE NEGRA. Alguém precisa\n"
	.string "ter coragem. Você entende, não\l"
	.string "entende?$"

Galar_Spikemuth_Base_EventScript_Boss_Lose::
	.string "ROSE: Mil anos... e eu esqueci de hoje.$"

Galar_Spikemuth_Base_EventScript_Boss_After::
	.string "ROSE: O LEON me pediu um dia. UM dia. E eu\n"
	.string "não dei.\p"
	.string "Vou me entregar. Cuide do dia de hoje\n"
	.string "por mim.$"

