Hisui_Charco1_MapScripts::
	.byte 0

Hisui_Charco1_EventScript_Sign1::
	msgbox Hisui_Charco1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Charco1_EventScript_Sign1_Text::
	.string "CHARCO CARMIM\p"
	.string "As flores fingem dormir.$"

Hisui_Charco1_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CHARCO1_T1, Hisui_Charco1_EventScript_T1_Intro, Hisui_Charco1_EventScript_T1_Lose
	msgbox Hisui_Charco1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco1_EventScript_T1_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Hisui_Charco1_EventScript_T1_Lose::
	.string "Ficou nublado de repente.$"

Hisui_Charco1_EventScript_T1_After::
	.string "Amanhã faz sol outra vez.$"

Hisui_Charco1_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CHARCO1_T2, Hisui_Charco1_EventScript_T2_Intro, Hisui_Charco1_EventScript_T2_Lose
	msgbox Hisui_Charco1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco1_EventScript_T2_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Hisui_Charco1_EventScript_T2_Lose::
	.string "Mais uma para a sua lista.$"

Hisui_Charco1_EventScript_T2_After::
	.string "Continue. Eu torço por você.$"

Hisui_Charco1_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CHARCO1_T3, Hisui_Charco1_EventScript_T3_Intro, Hisui_Charco1_EventScript_T3_Lose
	msgbox Hisui_Charco1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco1_EventScript_T3_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Hisui_Charco1_EventScript_T3_Lose::
	.string "Eles vão saber agora...$"

Hisui_Charco1_EventScript_T3_After::
	.string "Não conta para eles, por favor!$"

Hisui_Charco1_EventScript_T4::
	trainerbattle_single TRAINER_HISUI_CHARCO1_T4, Hisui_Charco1_EventScript_T4_Intro, Hisui_Charco1_EventScript_T4_Lose
	msgbox Hisui_Charco1_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco1_EventScript_T4_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Hisui_Charco1_EventScript_T4_Lose::
	.string "Ele estranhou o clima.$"

Hisui_Charco1_EventScript_T4_After::
	.string "Um dia volto com ele para a terra dele.$"

Hisui_Charco1_EventScript_Item1::
	finditem ITEM_PEAT_BLOCK
	end

Hisui_Charco1_EventScript_Item2::
	finditem ITEM_BIG_ROOT
	end

