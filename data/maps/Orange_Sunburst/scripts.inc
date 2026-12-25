Orange_Sunburst_MapScripts::
	.byte 0

Orange_Sunburst_EventScript_Sign1::
	msgbox Orange_Sunburst_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Sunburst_EventScript_Sign1_Text::
	.string "ILHA RAIO DE SOL\p"
	.string "Terra do vidro soprado e do ONIX de\n"
	.string "cristal.$"

Orange_Sunburst_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_SUNBURST_T1, Orange_Sunburst_EventScript_T1_Intro, Orange_Sunburst_EventScript_T1_Lose
	msgbox Orange_Sunburst_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Sunburst_EventScript_T1_Intro::
	.string "A minha tática é secreta. Observe!$"

Orange_Sunburst_EventScript_T1_Lose::
	.string "Você observou bem demais.$"

Orange_Sunburst_EventScript_T1_After::
	.string "Vou inventar outra ainda mais secreta.$"

Orange_Sunburst_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_SUNBURST_T2, Orange_Sunburst_EventScript_T2_Intro, Orange_Sunburst_EventScript_T2_Lose
	msgbox Orange_Sunburst_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Sunburst_EventScript_T2_Intro::
	.string "Você tem cara de quem veio de longe!$"

Orange_Sunburst_EventScript_T2_Lose::
	.string "De longe e muito forte!$"

Orange_Sunburst_EventScript_T2_After::
	.string "Conta como é a comida de lá?$"

Orange_Sunburst_EventScript_T3::
	trainerbattle_single TRAINER_ORANGE_SUNBURST_T3, Orange_Sunburst_EventScript_T3_Intro, Orange_Sunburst_EventScript_T3_Lose
	msgbox Orange_Sunburst_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Orange_Sunburst_EventScript_T3_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Orange_Sunburst_EventScript_T3_Lose::
	.string "O eco nunca me venceu.$"

Orange_Sunburst_EventScript_T3_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Orange_Sunburst_EventScript_LegendZapdos::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Orange_Sunburst_EventScript_LegendZapdos_Asleep
	setwildbattle SPECIES_ZAPDOS, 58
	waitse
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Orange_Sunburst_EventScript_LegendZapdos_Fainted
	setflag FLAG_ORANGE_HIDE_ZAPDOS
	release
	end

Orange_Sunburst_EventScript_LegendZapdos_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ORANGE_HIDE_ZAPDOS
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Orange_Sunburst_EventScript_LegendZapdos_Asleep::
	msgbox Orange_Sunburst_EventScript_LegendZapdos_Text, MSGBOX_DEFAULT
	release
	end

Orange_Sunburst_EventScript_LegendZapdos_Text::
	.string "O céu está limpo, mas os seus cabelos\n"
	.string "ficam em pé.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Orange_Sunburst_EventScript_Item1::
	finditem ITEM_SHINY_STONE
	end

Orange_Sunburst_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

