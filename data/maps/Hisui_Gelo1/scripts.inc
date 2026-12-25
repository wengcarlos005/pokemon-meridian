Hisui_Gelo1_MapScripts::
	.byte 0

Hisui_Gelo1_EventScript_Sign1::
	msgbox Hisui_Gelo1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Gelo1_EventScript_Sign1_Text::
	.string "TERRAS GELADAS ALABASTRO\p"
	.string "Não pare de andar.$"

Hisui_Gelo1_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_GELO1_T1, Hisui_Gelo1_EventScript_T1_Intro, Hisui_Gelo1_EventScript_T1_Lose
	msgbox Hisui_Gelo1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Gelo1_EventScript_T1_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Hisui_Gelo1_EventScript_T1_Lose::
	.string "É bonito e bate forte!$"

Hisui_Gelo1_EventScript_T1_After::
	.string "Posso só fazer um carinho nele?$"

Hisui_Gelo1_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_GELO1_T2, Hisui_Gelo1_EventScript_T2_Intro, Hisui_Gelo1_EventScript_T2_Lose
	msgbox Hisui_Gelo1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Gelo1_EventScript_T2_Intro::
	.string "Quero um retrato da minha vitória!$"

Hisui_Gelo1_EventScript_T2_Lose::
	.string "Pode apagar essa foto.$"

Hisui_Gelo1_EventScript_T2_After::
	.string "Fica a foto da amizade, então.$"

Hisui_Gelo1_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_GELO1_T3, Hisui_Gelo1_EventScript_T3_Intro, Hisui_Gelo1_EventScript_T3_Lose
	msgbox Hisui_Gelo1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Gelo1_EventScript_T3_Intro::
	.string "A minha tática é secreta. Observe!$"

Hisui_Gelo1_EventScript_T3_Lose::
	.string "Você observou bem demais.$"

Hisui_Gelo1_EventScript_T3_After::
	.string "Vou inventar outra ainda mais secreta.$"

Hisui_Gelo1_EventScript_LegendRegigigas::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Hisui_Gelo1_EventScript_LegendRegigigas_Asleep
	setwildbattle SPECIES_REGIGIGAS, 55
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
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
	setflag FLAG_HISUI_HIDE_REGIGIGAS
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Hisui_Gelo1_EventScript_LegendRegigigas_Asleep::
	msgbox Hisui_Gelo1_EventScript_LegendRegigigas_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Gelo1_EventScript_LegendRegigigas_Text::
	.string "Sete pontos acendem no escuro do\n"
	.string "templo de gelo.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Hisui_Gelo1_EventScript_Item1::
	finditem ITEM_ICE_STONE
	end

Hisui_Gelo1_EventScript_Item2::
	finditem ITEM_RAZOR_CLAW
	end

