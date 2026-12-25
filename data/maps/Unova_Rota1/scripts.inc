Unova_Rota1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Rota1_OnTransition
	.byte 0

Unova_Rota1_OnTransition::
	call Unova_Rota1_ShowDiscurso
	end

Unova_Rota1_EventScript_Sign1::
	msgbox Unova_Rota1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota1_EventScript_Sign1_Text::
	.string "ROTA 1\p"
	.string "Sul: NUVEMA - Norte: STRIATON$"

Unova_Rota1_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA1_T1, Unova_Rota1_EventScript_T1_Intro, Unova_Rota1_EventScript_T1_Lose
	msgbox Unova_Rota1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota1_EventScript_T1_Intro::
	.string "Vi você andando e pensei: é agora!$"

Unova_Rota1_EventScript_T1_Lose::
	.string "Pensei errado.$"

Unova_Rota1_EventScript_T1_After::
	.string "Eu penso rápido demais.$"

Unova_Rota1_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA1_T2, Unova_Rota1_EventScript_T2_Intro, Unova_Rota1_EventScript_T2_Lose
	msgbox Unova_Rota1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota1_EventScript_T2_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Unova_Rota1_EventScript_T2_Lose::
	.string "Era só uma pedra.$"

Unova_Rota1_EventScript_T2_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Unova_Rota1_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA1_T3, Unova_Rota1_EventScript_T3_Intro, Unova_Rota1_EventScript_T3_Lose
	msgbox Unova_Rota1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota1_EventScript_T3_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Unova_Rota1_EventScript_T3_Lose::
	.string "Você passou por cima.$"

Unova_Rota1_EventScript_T3_After::
	.string "Treino é todo dia, chuva ou sol.$"

Unova_Rota1_EventScript_Item1::
	finditem ITEM_POTION
	end

Unova_Rota1_EventScript_Item2::
	finditem ITEM_REPEAT_BALL
	end

Unova_Rota1_ShowDiscurso::
	goto_if_set FLAG_UNOVA_TALE_DISCURSO, Unova_Rota1_HideDiscurso
	clearflag FLAG_TEMP_14
	return

Unova_Rota1_HideDiscurso::
	setflag FLAG_TEMP_14
	return

Unova_Rota1_EventScript_TaleDiscurso::
	lock
	faceplayer
	msgbox Unova_Rota1_EventScript_TaleDiscurso_Text, MSGBOX_DEFAULT
	msgbox Unova_Rota1_EventScript_TaleDiscurso_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_DISCURSO
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota1_EventScript_TaleDiscurso_Text::
	.string "GHETSIS: Senhoras e senhores! Eu sou\n"
	.string "GHETSIS, da EQUIPE PLASMA!\p"
	.string "Vocês dizem que amam os POKéMON. Mas\n"
	.string "eles já disseram se amam vocês?\p"
	.string "A única resposta justa é a LIBERTAÇÃO.\n"
	.string "Pensem nisso!$"

Unova_Rota1_EventScript_TaleDiscurso_After::
	.string "A multidão cochicha e vai embora. Um\n"
	.string "rapaz de cabelo verde ficou parado,\l"
	.string "ouvindo a sua POKé BOLA.$"

