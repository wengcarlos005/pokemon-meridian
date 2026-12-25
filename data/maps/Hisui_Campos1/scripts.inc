Hisui_Campos1_MapScripts::
	.byte 0

Hisui_Campos1_EventScript_Sign1::
	msgbox Hisui_Campos1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Campos1_EventScript_Sign1_Text::
	.string "CAMPOS OBSIDIANA\p"
	.string "Trilha dos cavalos de fogo.$"

Hisui_Campos1_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CAMPOS1_T1, Hisui_Campos1_EventScript_T1_Intro, Hisui_Campos1_EventScript_T1_Lose
	msgbox Hisui_Campos1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos1_EventScript_T1_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Hisui_Campos1_EventScript_T1_Lose::
	.string "A regra não falava em perder.$"

Hisui_Campos1_EventScript_T1_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Hisui_Campos1_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CAMPOS1_T2, Hisui_Campos1_EventScript_T2_Intro, Hisui_Campos1_EventScript_T2_Lose
	msgbox Hisui_Campos1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos1_EventScript_T2_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Hisui_Campos1_EventScript_T2_Lose::
	.string "Aguenta e sobra.$"

Hisui_Campos1_EventScript_T2_After::
	.string "Bebe água e não corre na descida.$"

Hisui_Campos1_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CAMPOS1_T3, Hisui_Campos1_EventScript_T3_Intro, Hisui_Campos1_EventScript_T3_Lose
	msgbox Hisui_Campos1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos1_EventScript_T3_Intro::
	.string "Já fui mais jovem, mas nunca fui mais\n"
	.string "forte!$"

Hisui_Campos1_EventScript_T3_Lose::
	.string "Fui mais forte, sim. Ontem.$"

Hisui_Campos1_EventScript_T3_After::
	.string "A estrada ensina quem anda nela.$"

Hisui_Campos1_EventScript_T4::
	trainerbattle_single TRAINER_HISUI_CAMPOS1_T4, Hisui_Campos1_EventScript_T4_Intro, Hisui_Campos1_EventScript_T4_Lose
	msgbox Hisui_Campos1_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos1_EventScript_T4_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Hisui_Campos1_EventScript_T4_Lose::
	.string "E agora a batalha.$"

Hisui_Campos1_EventScript_T4_After::
	.string "Se achar um chapéu, é meu.$"

Hisui_Campos1_EventScript_Item1::
	finditem ITEM_POTION
	end

Hisui_Campos1_EventScript_Item2::
	finditem ITEM_HEAVY_BALL
	end

