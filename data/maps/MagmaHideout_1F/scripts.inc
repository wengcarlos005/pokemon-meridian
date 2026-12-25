MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

MagmaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, MagmaHideout_1F_Text_Grunt1Intro, MagmaHideout_1F_Text_Grunt1Defeat
	msgbox MagmaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, MagmaHideout_1F_Text_Grunt2Intro, MagmaHideout_1F_Text_Grunt2Defeat
	msgbox MagmaHideout_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_Text_Grunt1Intro:
	.string "Na chamada da EQUIPE MAGMA, as tarefas\n"
	.string "importantes são dadas pela ordem da\l"
	.string "fila.\p"
	.string "Por isso estou neste cantinho. Sempre\n"
	.string "chego atrasado!$"

MagmaHideout_1F_Text_Grunt1Defeat:
	.string "Também sempre chego atrasado ao\n"
	.string "treino!\p"
	.string "Odeio admitir, mas sou fracote…$"

MagmaHideout_1F_Text_Grunt1PostBattle:
	.string "Tá, de agora em diante vou me esforçar\n"
	.string "um pouco mais…$"

MagmaHideout_1F_Text_Grunt2Intro:
	.string "Nosso líder mandou cavar o MT. CHIMNEY,\n"
	.string "então cavamos e cavamos.\p"
	.string "E, cavando, achamos algo de cair o\n"
	.string "queixo!\p"
	.string "O que achamos?\p"
	.string "Fuhahaha! Só conto se você me vencer!$"

MagmaHideout_1F_Text_Grunt2Defeat:
	.string "Arrgh! Derrubado!$"

MagmaHideout_1F_Text_Grunt2PostBattle:
	.string "Pensando bem, não conto. Você vai\n"
	.string "descobrir quando chegar lá!\p"
	.string "É melhor deixar a surpresa para o fim,\n"
	.string "não acha?$"

