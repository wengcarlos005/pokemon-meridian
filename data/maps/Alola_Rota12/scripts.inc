Alola_Rota12_MapScripts::
	.byte 0

Alola_Rota12_EventScript_Sign1::
	msgbox Alola_Rota12_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota12_EventScript_Sign1_Text::
	.string "DESERTO HAINA\p"
	.string "As dunas mudam de lugar.$"

Alola_Rota12_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA12_T1, Alola_Rota12_EventScript_T1_Intro, Alola_Rota12_EventScript_T1_Lose
	msgbox Alola_Rota12_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota12_EventScript_T1_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Alola_Rota12_EventScript_T1_Lose::
	.string "Era só uma pedra.$"

Alola_Rota12_EventScript_T1_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Alola_Rota12_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA12_T2, Alola_Rota12_EventScript_T2_Intro, Alola_Rota12_EventScript_T2_Lose
	msgbox Alola_Rota12_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota12_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Alola_Rota12_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Alola_Rota12_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Alola_Rota12_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA12_T3, Alola_Rota12_EventScript_T3_Intro, Alola_Rota12_EventScript_T3_Lose
	msgbox Alola_Rota12_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota12_EventScript_T3_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Alola_Rota12_EventScript_T3_Lose::
	.string "Que palavras duras!$"

Alola_Rota12_EventScript_T3_After::
	.string "Obrigado pela força. Literalmente.$"

Alola_Rota12_EventScript_LegendTapu_Bulu::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Alola_Rota12_EventScript_LegendTapu_Bulu_Asleep
	setwildbattle SPECIES_TAPU_BULU, 48
	waitse
	playmoncry SPECIES_TAPU_BULU, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Rota12_EventScript_LegendTapu_Bulu_Fainted
	setflag FLAG_ALOLA_HIDE_TAPU_BULU
	release
	end

Alola_Rota12_EventScript_LegendTapu_Bulu_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_TAPU_BULU
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Rota12_EventScript_LegendTapu_Bulu_Asleep::
	msgbox Alola_Rota12_EventScript_LegendTapu_Bulu_Text, MSGBOX_DEFAULT
	release
	end

Alola_Rota12_EventScript_LegendTapu_Bulu_Text::
	.string "Um sino de madeira toca sozinho entre\n"
	.string "as ruínas.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Alola_Rota12_EventScript_Item1::
	finditem ITEM_SOFT_SAND
	end

Alola_Rota12_EventScript_Item2::
	finditem ITEM_STAR_PIECE
	end

Alola_Rota12_EventScript_TaleSombra::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Rota12_EventScript_TaleSombra_Asleep
	goto_if_unset FLAG_ALOLA_RIFT_MARSHADOW, Alola_Rota12_EventScript_TaleSombra_0
	msgbox Alola_Rota12_EventScript_TaleSombra_Empty, MSGBOX_DEFAULT
	release
	end

Alola_Rota12_EventScript_TaleSombra_Asleep::
	msgbox Alola_Rota12_EventScript_TaleSombra_Hint, MSGBOX_DEFAULT
	release
	end

Alola_Rota12_EventScript_TaleSombra_0::
	bufferspeciesname STR_VAR_1, SPECIES_MARSHADOW
	msgbox Alola_Rota12_EventScript_TaleSombra_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_MARSHADOW, 63
	playmoncry SPECIES_MARSHADOW, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_MARSHADOW
	setflag FLAG_ALOLA_TALE_SOMBRA
	release
	end

Alola_Rota12_EventScript_TaleSombra_Text::
	.string "A sua sombra ficou para trás e imitou um\n"
	.string "soco. É o {STR_VAR_1}! Quer enfrentar?$"

Alola_Rota12_EventScript_TaleSombra_Hint::
	.string "Nesta pedra as sombras parecem treinar\n"
	.string "luta quando ninguém olha.$"

Alola_Rota12_EventScript_TaleSombra_Empty::
	.string "Agora a sombra é só a sua.$"

