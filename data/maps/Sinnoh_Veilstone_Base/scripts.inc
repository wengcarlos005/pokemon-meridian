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
	.string "Você é o tal CAMPEÃO de fora? Sou a\n"
	.string "comandante MARS!$"

Sinnoh_Veilstone_Base_EventScript_Grunt2_Lose::
	.string "PURUGLY, não!$"

Sinnoh_Veilstone_Base_EventScript_Grunt2_After::
	.string "O chefe está logo atrás. Boa sorte. Vai\n"
	.string "precisar.$"

Sinnoh_Veilstone_Base_EventScript_Boss::
	lock
	faceplayer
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
	.string "CYRUS: A emoção é um defeito. Raiva,\n"
	.string "alegria, saudade... tudo isso machuca.\p"
	.string "Vou apagar este mundo e fazer outro,\n"
	.string "sem espírito. Comece por não sentir a\l"
	.string "derrota.$"

Sinnoh_Veilstone_Base_EventScript_Boss_Lose::
	.string "CYRUS: O que é... isto que eu sinto?$"

Sinnoh_Veilstone_Base_EventScript_Boss_After::
	.string "CYRUS: O seu laço com eles não cabe nas\n"
	.string "minhas contas.\p"
	.string "Eu vou procurar um lugar vazio. Fique\n"
	.string "com o seu mundo barulhento.$"

