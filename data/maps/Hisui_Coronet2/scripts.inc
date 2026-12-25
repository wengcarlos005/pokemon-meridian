Hisui_Coronet2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Coronet2_OnTransition
	.byte 0

Hisui_Coronet2_OnTransition::
	call Hisui_Coronet2_ShowFendaCeu
	end

Hisui_Coronet2_EventScript_Sign1::
	msgbox Hisui_Coronet2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Coronet2_EventScript_Sign1_Text::
	.string "CAMINHO DOS PILARES\p"
	.string "O céu rachou logo acima.$"

Hisui_Coronet2_EventScript_Rival::
	lock
	faceplayer
	msgbox Hisui_Coronet2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_RIVAL_3, Hisui_Coronet2_EventScript_Rival_Lose
	msgbox Hisui_Coronet2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Coronet2_EventScript_Rival_Intro::
	.string "AKARI: Depois dali só tem céu. Você vai\n"
	.string "voltar para o seu tempo, né?\p"
	.string "Então luta comigo uma última vez.\n"
	.string "Devagar, para durar!$"

Hisui_Coronet2_EventScript_Rival_Lose::
	.string "AKARI: Acabou tão rápido...$"

Hisui_Coronet2_EventScript_Rival_After::
	.string "AKARI: Daqui a centenas de anos alguém\n"
	.string "vai ler a minha POKéDEX. Se for você,\l"
	.string "sorri. Eu vou saber.$"

Hisui_Coronet2_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CORONET2_T1, Hisui_Coronet2_EventScript_T1_Intro, Hisui_Coronet2_EventScript_T1_Lose
	msgbox Hisui_Coronet2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T1_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Hisui_Coronet2_EventScript_T1_Lose::
	.string "O dia ainda não acabou... acabou?$"

Hisui_Coronet2_EventScript_T1_After::
	.string "Prometo de novo amanhã.$"

Hisui_Coronet2_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CORONET2_T2, Hisui_Coronet2_EventScript_T2_Intro, Hisui_Coronet2_EventScript_T2_Lose
	msgbox Hisui_Coronet2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T2_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Hisui_Coronet2_EventScript_T2_Lose::
	.string "Um dia. Hoje não.$"

Hisui_Coronet2_EventScript_T2_After::
	.string "Deixa um lugar para mim lá.$"

Hisui_Coronet2_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CORONET2_T3, Hisui_Coronet2_EventScript_T3_Intro, Hisui_Coronet2_EventScript_T3_Lose
	msgbox Hisui_Coronet2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T3_Intro::
	.string "Todo mundo aqui me conhece. Agora você\n"
	.string "também!$"

Hisui_Coronet2_EventScript_T3_Lose::
	.string "E agora eu conheço você.$"

Hisui_Coronet2_EventScript_T3_After::
	.string "Fala para eles que eu lutei bem!$"

Hisui_Coronet2_EventScript_Item1::
	finditem ITEM_PP_MAX
	end

Hisui_Coronet2_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

Hisui_Coronet2_EventScript_Item3::
	finditem ITEM_STAR_PIECE
	end

Hisui_Coronet2_ShowFendaCeu::
	goto_if_unset FLAG_HISUI_TALE_EXILIO, Hisui_Coronet2_HideFendaCeu
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Hisui_Coronet2_HideFendaCeu
	clearflag FLAG_TEMP_14
	return

Hisui_Coronet2_HideFendaCeu::
	setflag FLAG_TEMP_14
	return

Hisui_Coronet2_EventScript_TaleFendaCeu::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_TALE_FENDACEU, Hisui_Coronet2_EventScript_TaleFendaCeu_Done
	msgbox Hisui_Coronet2_EventScript_TaleFendaCeu_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Hisui_Coronet2_EventScript_TaleFendaCeu_Go
Hisui_Coronet2_EventScript_TaleFendaCeu_Done::
	msgbox Hisui_Coronet2_EventScript_TaleFendaCeu_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Hisui_Coronet2_EventScript_TaleFendaCeu_Go::
	closemessage
	setdynamicwarp MAP_HISUI_CORONET2, 14, 28
	warp MAP_HISUI_CORONET2_FENDA_CEU, 11, 17
	waitstate
	release
	end

Hisui_Coronet2_EventScript_TaleFendaCeu_Text::
	.string "ADAMAN: O TEMPO está saindo pela fenda!\n"
	.string "O nosso SINNOH, o verdadeiro!\p"
	.string "IRIDA: O ESPAÇO também! O NOSSO\n"
	.string "SINNOH!\p"
	.string "Os dois se olham. ...E se o SINNOH dos\n"
	.string "dois clãs forem DOIS POKéMON?\p"
	.string "ADAMAN: Suba conosco. Com a corrente.\n"
	.string "Está na hora de saber.$"

Hisui_Coronet2_EventScript_TaleFendaCeu_Again::
	.string "ADAMAN: Quer voltar à fenda?$"

