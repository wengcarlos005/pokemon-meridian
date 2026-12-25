Hisui_Charco1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Charco1_OnTransition
	.byte 0

Hisui_Charco1_OnTransition::
	call Hisui_Charco1_ShowLilligant
	end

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

Hisui_Charco1_ShowLilligant::
	goto_if_set FLAG_HISUI_TALE_LILLIGANT, Hisui_Charco1_HideLilligant
	goto_if_unset FLAG_HISUI_TALE_KLEAVOR, Hisui_Charco1_HideLilligant
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Hisui_Charco1_HideLilligant
	clearflag FLAG_TEMP_14
	return

Hisui_Charco1_HideLilligant::
	setflag FLAG_TEMP_14
	return

Hisui_Charco1_EventScript_TaleLilligant::
	lock
	faceplayer
	msgbox Hisui_Charco1_EventScript_TaleLilligant_Text, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Charco1_EventScript_TaleLilligant_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_LILLIGANT
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Charco1_EventScript_TaleLilligant_Text::
	.string "AREZU: A senhora do CHARCO, a\n"
	.string "LILLIGANT, dança sem parar há três\l"
	.string "dias! O raio a pegou!\p"
	.string "Eu não quero que ninguém bata nela. Mas\n"
	.string "se ela não parar, vai se quebrar. Me\l"
	.string "ajude!$"

Hisui_Charco1_EventScript_TaleLilligant_After::
	.string "A dança fica lenta... e para. A LILLIGANT\n"
	.string "faz uma reverência.\p"
	.string "AREZU: O clã PÉROLA e o clã DIAMANTE\n"
	.string "nunca concordam. Hoje concordamos:\l"
	.string "você é gente boa.$"

Hisui_Charco1_EventScript_TaleAmor::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Hisui_Charco1_EventScript_TaleAmor_Asleep
	goto_if_unset FLAG_HISUI_RIFT_ENAMORUS_INCARNATE, Hisui_Charco1_EventScript_TaleAmor_0
	msgbox Hisui_Charco1_EventScript_TaleAmor_Empty, MSGBOX_DEFAULT
	release
	end

Hisui_Charco1_EventScript_TaleAmor_Asleep::
	msgbox Hisui_Charco1_EventScript_TaleAmor_Hint, MSGBOX_DEFAULT
	release
	end

Hisui_Charco1_EventScript_TaleAmor_0::
	bufferspeciesname STR_VAR_1, SPECIES_ENAMORUS_INCARNATE
	msgbox Hisui_Charco1_EventScript_TaleAmor_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_ENAMORUS_INCARNATE, 65
	playmoncry SPECIES_ENAMORUS_INCARNATE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_HISUI_RIFT_ENAMORUS_INCARNATE
	setflag FLAG_HISUI_TALE_AMOR
	release
	end

Hisui_Charco1_EventScript_TaleAmor_Text::
	.string "O charco inteiro floresceu de repente.\n"
	.string "É a {STR_VAR_1}, que traz a primavera!\l"
	.string "Quer enfrentar?$"

Hisui_Charco1_EventScript_TaleAmor_Hint::
	.string "Aqui o inverno demora a ir embora. A\n"
	.string "primavera foi visitar os três irmãos\l"
	.string "dela, dizem.$"

Hisui_Charco1_EventScript_TaleAmor_Empty::
	.string "Flores por toda parte.$"

