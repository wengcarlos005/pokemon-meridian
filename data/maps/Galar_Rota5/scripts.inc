Galar_Rota5_MapScripts::
	.byte 0

Galar_Rota5_EventScript_Sign1::
	msgbox Galar_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Creche e ponte. Norte: HULBURY$"

Galar_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA5_T1, Galar_Rota5_EventScript_T1_Intro, Galar_Rota5_EventScript_T1_Lose
	msgbox Galar_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota5_EventScript_T1_Intro::
	.string "Vou te mostrar como se faz nesta\n"
	.string "região!$"

Galar_Rota5_EventScript_T1_Lose::
	.string "Aqui a gente também perde, às vezes.$"

Galar_Rota5_EventScript_T1_After::
	.string "Volte sempre. Mas avise antes.$"

Galar_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA5_T2, Galar_Rota5_EventScript_T2_Intro, Galar_Rota5_EventScript_T2_Lose
	msgbox Galar_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota5_EventScript_T2_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Galar_Rota5_EventScript_T2_Lose::
	.string "O caminho é todo seu.$"

Galar_Rota5_EventScript_T2_After::
	.string "Boa viagem. De verdade.$"

Galar_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA5_T3, Galar_Rota5_EventScript_T3_Intro, Galar_Rota5_EventScript_T3_Lose
	msgbox Galar_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota5_EventScript_T3_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Galar_Rota5_EventScript_T3_Lose::
	.string "Só não correm da derrota...$"

Galar_Rota5_EventScript_T3_After::
	.string "Tênis novos, bolhas novas.$"

Galar_Rota5_EventScript_Item1::
	finditem ITEM_TART_APPLE
	end

Galar_Rota5_EventScript_Item2::
	finditem ITEM_EVIOLITE
	end

