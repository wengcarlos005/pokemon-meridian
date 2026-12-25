Johto_Route42_MapScripts::
	.byte 0

Johto_Route42_EventScript_Sign1::
	msgbox Johto_Route42_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route42_EventScript_Sign1_Text::
	.string "ROTA 42 ECRUTEAK CITY - MAHOGANY TOWN$"

Johto_Route42_EventScript_Route42_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE42_1, Johto_Route42_EventScript_Route42_1_Intro, Johto_Route42_EventScript_Route42_1_Lose
	msgbox Johto_Route42_EventScript_Route42_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route42_EventScript_Route42_1_Intro::
	.string "Esta montanha deu um passo!$"

Johto_Route42_EventScript_Route42_1_Lose::
	.string "Você é para valer!$"

Johto_Route42_EventScript_Route42_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route42_EventScript_Route42_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE42_2, Johto_Route42_EventScript_Route42_2_Intro, Johto_Route42_EventScript_Route42_2_Lose
	msgbox Johto_Route42_EventScript_Route42_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route42_EventScript_Route42_2_Intro::
	.string "Meus aparelhos apontam todos para o\n"
	.string "leste!$"

Johto_Route42_EventScript_Route42_2_Lose::
	.string "Você é para valer!$"

Johto_Route42_EventScript_Route42_2_After::
	.string "A estrada à frente é sua.$"

Johto_Route42_EventScript_Route42_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE42_3, Johto_Route42_EventScript_Route42_3_Intro, Johto_Route42_EventScript_Route42_3_Lose
	msgbox Johto_Route42_EventScript_Route42_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route42_EventScript_Route42_3_Intro::
	.string "O vento norte anda sobre a água!$"

Johto_Route42_EventScript_Route42_3_Lose::
	.string "Você é para valer!$"

Johto_Route42_EventScript_Route42_3_After::
	.string "A estrada à frente é sua.$"

Johto_Route42_EventScript_Item::
	finditem ITEM_MAX_POTION
	end

Johto_Route42_EventScript_Suicune::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 4, Johto_Route42_EventScript_Suicune_Asleep
	setwildbattle SPECIES_SUICUNE, 42
	waitse
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Route42_EventScript_Suicune_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Route42_EventScript_Suicune_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_SUICUNE
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Route42_EventScript_Suicune_Stays::
	release
	end

Johto_Route42_EventScript_Suicune_Asleep::
	msgbox Johto_Route42_EventScript_Suicune_Text, MSGBOX_DEFAULT
	release
	end

Johto_Route42_EventScript_Suicune_Text::
	.string "Ele olha através de você, ouvindo algo\n"
	.string "muito distante.\p"
	.string "Talvez com 4 INSÍGNIAS DE JOHTO ele\n"
	.string "note você.$"

