Galar_Rota8_MapScripts::
	.byte 0

Galar_Rota8_EventScript_Sign1::
	msgbox Galar_Rota8_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota8_EventScript_Sign1_Text::
	.string "ROTA 8\p"
	.string "Ruínas e degraus gelados. Leste:\n"
	.string "CIRCHESTER$"

Galar_Rota8_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA8_T1, Galar_Rota8_EventScript_T1_Intro, Galar_Rota8_EventScript_T1_Lose
	msgbox Galar_Rota8_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota8_EventScript_T1_Intro::
	.string "Eu perdi uma aposta e tenho que\n"
	.string "batalhar com todos!$"

Galar_Rota8_EventScript_T1_Lose::
	.string "Mais uma para a conta...$"

Galar_Rota8_EventScript_T1_After::
	.string "Só faltam noventa e sete.$"

Galar_Rota8_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA8_T2, Galar_Rota8_EventScript_T2_Intro, Galar_Rota8_EventScript_T2_Lose
	msgbox Galar_Rota8_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota8_EventScript_T2_Intro::
	.string "Ei! Olho no olho é desafio!$"

Galar_Rota8_EventScript_T2_Lose::
	.string "Vou andar olhando para o chão.$"

Galar_Rota8_EventScript_T2_After::
	.string "Achei uma moeda assim, uma vez.$"

Galar_Rota8_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA8_T3, Galar_Rota8_EventScript_T3_Intro, Galar_Rota8_EventScript_T3_Lose
	msgbox Galar_Rota8_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota8_EventScript_T3_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Galar_Rota8_EventScript_T3_Lose::
	.string "Desmanchou tudo!$"

Galar_Rota8_EventScript_T3_After::
	.string "Duas horas de escova, no mínimo.$"

Galar_Rota8_EventScript_Item1::
	finditem ITEM_ICE_STONE
	end

Galar_Rota8_EventScript_Item2::
	finditem ITEM_RAZOR_CLAW
	end

Galar_Rota8_EventScript_TaleRegisCoroa::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Rota8_EventScript_TaleRegisCoroa_Asleep
	goto_if_unset FLAG_GALAR_RIFT_REGIELEKI, Galar_Rota8_EventScript_TaleRegisCoroa_0
	goto_if_unset FLAG_GALAR_RIFT_REGIDRAGO, Galar_Rota8_EventScript_TaleRegisCoroa_1
	msgbox Galar_Rota8_EventScript_TaleRegisCoroa_Empty, MSGBOX_DEFAULT
	release
	end

Galar_Rota8_EventScript_TaleRegisCoroa_Asleep::
	msgbox Galar_Rota8_EventScript_TaleRegisCoroa_Hint, MSGBOX_DEFAULT
	release
	end

Galar_Rota8_EventScript_TaleRegisCoroa_0::
	bufferspeciesname STR_VAR_1, SPECIES_REGIELEKI
	msgbox Galar_Rota8_EventScript_TaleRegisCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_REGIELEKI, 68
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_REGIELEKI
	release
	end

Galar_Rota8_EventScript_TaleRegisCoroa_1::
	bufferspeciesname STR_VAR_1, SPECIES_REGIDRAGO
	msgbox Galar_Rota8_EventScript_TaleRegisCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_REGIDRAGO, 68
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_REGIDRAGO
	setflag FLAG_GALAR_TALE_REGISCOROA
	release
	end

Galar_Rota8_EventScript_TaleRegisCoroa_Text::
	.string "As pedras do chão formam pontinhos que\n"
	.string "acendem. É o {STR_VAR_1}! Quer\l"
	.string "enfrentar?$"

Galar_Rota8_EventScript_TaleRegisCoroa_Hint::
	.string "Pedras com pontinhos gravados. Parecem\n"
	.string "letras. Parecem esperar.$"

Galar_Rota8_EventScript_TaleRegisCoroa_Empty::
	.string "Os pontinhos se apagaram.$"

