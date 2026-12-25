Galar_Rota5_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Rota5_OnTransition
	.byte 0

Galar_Rota5_OnTransition::
	call Galar_Rota5_ShowYellPonte
	end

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

Galar_Rota5_ShowYellPonte::
	goto_if_set FLAG_GALAR_TALE_YELLPONTE, Galar_Rota5_HideYellPonte
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Galar_Rota5_HideYellPonte
	clearflag FLAG_TEMP_14
	return

Galar_Rota5_HideYellPonte::
	setflag FLAG_TEMP_14
	return

Galar_Rota5_EventScript_TaleYellPonte::
	lock
	faceplayer
	msgbox Galar_Rota5_EventScript_TaleYellPonte_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_YELL_PONTE, Galar_Rota5_EventScript_TaleYellPonte_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_YELL_PONTE, Galar_Rota5_EventScript_TaleYellPonte_F1_Lose
Galar_Rota5_EventScript_TaleYellPonte_F1::
	giveitem ITEM_THROAT_SPRAY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Rota5_EventScript_TaleYellPonte_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_YELLPONTE
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Rota5_EventScript_TaleYellPonte_Text::
	.string "YELL: Nesta ponte só passa quem gritar\n"
	.string "MARNIE! Mais alto! MAIS ALTO!\p"
	.string "Não gritou direito? Então luta!$"

Galar_Rota5_EventScript_TaleYellPonte_F1_Lose::
	.string "YELL: Perdemos a voz!$"

Galar_Rota5_EventScript_TaleYellPonte_After::
	.string "YELL: Buááá! A MARNIE não pode saber\n"
	.string "disso! Toma a bicicleta... digo, isto\l"
	.string "aqui, e não conta!$"

