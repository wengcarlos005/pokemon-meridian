Sinnoh_Veilstone_Base_MapScripts::
	.byte 0

Sinnoh_Veilstone_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_SINNOH_GRUNT_1, Sinnoh_Veilstone_Base_EventScript_Grunt1_Intro, Sinnoh_Veilstone_Base_EventScript_Grunt1_Lose
	msgbox Sinnoh_Veilstone_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Veilstone_Base_EventScript_Grunt1_Intro::
	.string "Ninguém entra no QG da EQUIPE\n"
	.string "GALÁCTICA!$"

Sinnoh_Veilstone_Base_EventScript_Grunt1_Lose::
	.string "A minha folha de ponto...$"

Sinnoh_Veilstone_Base_EventScript_Grunt1_After::
	.string "O senhor CYRUS vai criar um mundo novo.\n"
	.string "Sem segunda-feira.$"

Sinnoh_Veilstone_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_GRUNT_2, Sinnoh_Veilstone_Base_EventScript_Grunt2_Intro, Sinnoh_Veilstone_Base_EventScript_Grunt2_Lose
	msgbox Sinnoh_Veilstone_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Veilstone_Base_EventScript_Grunt2_Intro::
	.string "MESPRIT, AZELF e UXIE estão nas\n"
	.string "máquinas, ali atrás. Eles gritam o dia\l"
	.string "todo.\p"
	.string "Eu, SATURN, só guardo a porta.$"

Sinnoh_Veilstone_Base_EventScript_Grunt2_Lose::
	.string "O botão... é aquele. Solte-os.$"

Sinnoh_Veilstone_Base_EventScript_Grunt2_After::
	.string "O chefe já tem o que queria: a CORRENTE\n"
	.string "VERMELHA. Ele vai para o MONTE CORONET.$"

Sinnoh_Veilstone_Base_EventScript_Boss::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Sinnoh_Veilstone_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SINNOH_BOSS, Sinnoh_Veilstone_Base_EventScript_Boss_Lose
	msgbox Sinnoh_Veilstone_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SINNOH_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_HOUNDOOMINITE
	release
	end

Sinnoh_Veilstone_Base_EventScript_Boss_Intro::
	.string "CYRUS: Dos cristais dos três POKéMON eu\n"
	.string "fiz a CORRENTE VERMELHA. Eles não\l"
	.string "servem mais.\p"
	.string "A emoção é um defeito. Raiva, alegria,\n"
	.string "saudade... tudo isso machuca. Vou fazer\l"
	.string "um mundo sem espírito.$"

Sinnoh_Veilstone_Base_EventScript_Boss_Lose::
	.string "CYRUS: Interessante. E curioso.$"

Sinnoh_Veilstone_Base_EventScript_Boss_After::
	.string "CYRUS: Leve isto. E solte os três dos\n"
	.string "lagos, se faz questão.\p"
	.string "Eu vou ao topo do MONTE CORONET criar o\n"
	.string "meu mundo. Você não vai me alcançar.$"

