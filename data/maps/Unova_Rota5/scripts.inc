Unova_Rota5_MapScripts::
	.byte 0

Unova_Rota5_EventScript_Sign1::
	msgbox Unova_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Ponte levadiça. Oeste: DRIFTVEIL$"

Unova_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA5_T1, Unova_Rota5_EventScript_T1_Intro, Unova_Rota5_EventScript_T1_Lose
	msgbox Unova_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota5_EventScript_T1_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Unova_Rota5_EventScript_T1_Lose::
	.string "O caminho é todo seu.$"

Unova_Rota5_EventScript_T1_After::
	.string "Boa viagem. De verdade.$"

Unova_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA5_T2, Unova_Rota5_EventScript_T2_Intro, Unova_Rota5_EventScript_T2_Lose
	msgbox Unova_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota5_EventScript_T2_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Unova_Rota5_EventScript_T2_Lose::
	.string "Agora sim, vou dormir.$"

Unova_Rota5_EventScript_T2_After::
	.string "Zzz... mais uma... zzz...$"

Unova_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA5_T3, Unova_Rota5_EventScript_T3_Intro, Unova_Rota5_EventScript_T3_Lose
	msgbox Unova_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota5_EventScript_T3_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Unova_Rota5_EventScript_T3_Lose::
	.string "Achei quem eu procurava!$"

Unova_Rota5_EventScript_T3_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Unova_Rota5_EventScript_Item1::
	finditem ITEM_METRONOME
	end

Unova_Rota5_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

