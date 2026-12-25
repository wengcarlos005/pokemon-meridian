Galar_Hammerlocke_NoiteNegra_MapScripts::
	.byte 0

Galar_Hammerlocke_NoiteNegra_EventScript_G1::
	trainerbattle_single TRAINER_GALAR_NOITE_NEGRA_G1, Galar_Hammerlocke_NoiteNegra_EventScript_G1_Intro, Galar_Hammerlocke_NoiteNegra_EventScript_G1_Lose
	msgbox Galar_Hammerlocke_NoiteNegra_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Galar_Hammerlocke_NoiteNegra_EventScript_G1_Intro::
	.string "COSMOS: O elevador está fora de\n"
	.string "serviço. O mundo também.$"

Galar_Hammerlocke_NoiteNegra_EventScript_G1_Lose::
	.string "COSMOS: Eu só cuido do elevador!$"

Galar_Hammerlocke_NoiteNegra_EventScript_G1_After::
	.string "COSMOS: O presidente diz que faltam mil\n"
	.string "anos para a energia acabar. E ele quer\l"
	.string "resolver HOJE.$"

Galar_Hammerlocke_NoiteNegra_EventScript_G2::
	trainerbattle_single TRAINER_GALAR_NOITE_NEGRA_G2, Galar_Hammerlocke_NoiteNegra_EventScript_G2_Intro, Galar_Hammerlocke_NoiteNegra_EventScript_G2_Lose
	msgbox Galar_Hammerlocke_NoiteNegra_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Galar_Hammerlocke_NoiteNegra_EventScript_G2_Intro::
	.string "COSMOS: Cuidado com a cabeça. O teto\n"
	.string "está caindo.$"

Galar_Hammerlocke_NoiteNegra_EventScript_G2_Lose::
	.string "COSMOS: Eu avisei.$"

Galar_Hammerlocke_NoiteNegra_EventScript_G2_After::
	.string "COSMOS: Aquilo lá embaixo... não é um\n"
	.string "POKéMON normal.$"

Galar_Hammerlocke_NoiteNegra_EventScript_Boss::
	lock
	faceplayer
	msgbox Galar_Hammerlocke_NoiteNegra_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_NOITE_NEGRA, Galar_Hammerlocke_NoiteNegra_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_NOITE_NEGRA, Galar_Hammerlocke_NoiteNegra_EventScript_Boss_F1_Lose
Galar_Hammerlocke_NoiteNegra_EventScript_Boss_F1::
	msgbox Galar_Hammerlocke_NoiteNegra_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	removeobject 2
	setflag FLAG_GALAR_TALE_NOITENEGRA
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Hammerlocke_NoiteNegra_EventScript_Boss_Text::
	.string "ROSE: Olá, desafiante! Desculpe\n"
	.string "interromper o campeonato.\p"
	.string "Daqui a mil anos GALAR fica sem energia.\n"
	.string "Pouca gente se importa. Eu me importo\l"
	.string "tanto que não pude esperar o fim da\l"
	.string "semana!\p"
	.string "O ETERNATUS vai nos dar luz para\n"
	.string "sempre. Só preciso que ninguém\l"
	.string "atrapalhe.$"

Galar_Hammerlocke_NoiteNegra_EventScript_Boss_F1_Lose::
	.string "ROSE: Que esplêndido! E que tarde\n"
	.string "demais.$"

Galar_Hammerlocke_NoiteNegra_EventScript_Boss_After::
	.string "O teto explode! LEON arremessa a bola...\n"
	.string "e o ETERNATUS a quebra no ar! LEON cai.\p"
	.string "HOP: IRMÃO!\p"
	.string "A ESPADA e o ESCUDO brilham. Dois uivos,\n"
	.string "muito antigos, enchem o céu. Os lobos\l"
	.string "estão do lado de vocês!\p"
	.string "HOP: AGORA! Acaba com isso!$"

Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus::
	lock
	faceplayer
	goto_if_unset FLAG_GALAR_TALE_NOITENEGRA, Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Asleep
	setwildbattle SPECIES_ETERNATUS, 58
	waitse
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Fainted
	setflag FLAG_GALAR_HIDE_ETERNATUS
	release
	end

Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_GALAR_HIDE_ETERNATUS
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Asleep::
	msgbox Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Text, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_NoiteNegra_EventScript_LegendEternatus_Text::
	.string "Um esqueleto de luz roxa, do tamanho de\n"
	.string "uma nuvem. O coração dele pulsa.$"

