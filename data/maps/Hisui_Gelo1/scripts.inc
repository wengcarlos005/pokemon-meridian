Hisui_Gelo1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Gelo1_OnTransition
	.byte 0

Hisui_Gelo1_OnTransition::
	call Hisui_Gelo1_ShowAvalugg
	end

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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Gelo1_EventScript_LegendRegigigas_Fainted
	setflag FLAG_HISUI_HIDE_REGIGIGAS
	release
	end

Hisui_Gelo1_EventScript_LegendRegigigas_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_REGIGIGAS
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Hisui_Gelo1_ShowAvalugg::
	goto_if_set FLAG_HISUI_TALE_AVALUGG, Hisui_Gelo1_HideAvalugg
	goto_if_unset FLAG_HISUI_TALE_ELECTRODE, Hisui_Gelo1_HideAvalugg
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Hisui_Gelo1_HideAvalugg
	clearflag FLAG_TEMP_14
	return

Hisui_Gelo1_HideAvalugg::
	setflag FLAG_TEMP_14
	return

Hisui_Gelo1_EventScript_TaleAvalugg::
	lock
	faceplayer
	msgbox Hisui_Gelo1_EventScript_TaleAvalugg_Text, MSGBOX_DEFAULT
	giveitem ITEM_ICE_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Gelo1_EventScript_TaleAvalugg_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_AVALUGG
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Gelo1_EventScript_TaleAvalugg_Text::
	.string "GAERIC: O NOBRE do gelo é do tamanho de\n"
	.string "uma montanha! E está em FÚRIA!\p"
	.string "GRAAAH! Os meus músculos não bastam!\n"
	.string "Os seus também não! Mas o seu CORAÇÃO,\l"
	.string "talvez!$"

Hisui_Gelo1_EventScript_TaleAvalugg_After::
	.string "A montanha se deita. A neve cai mansa.\p"
	.string "GAERIC: Os cinco NOBRES estão calmos!\n"
	.string "...Então por que o céu ficou VERMELHO?$"

