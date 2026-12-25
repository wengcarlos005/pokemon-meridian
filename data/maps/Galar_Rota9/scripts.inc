Galar_Rota9_MapScripts::
	.byte 0

Galar_Rota9_EventScript_Sign1::
	msgbox Galar_Rota9_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota9_EventScript_Sign1_Text::
	.string "ROTA 9\p"
	.string "Baía gelada. Norte: SPIKEMUTH$"

Galar_Rota9_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA9_T1, Galar_Rota9_EventScript_T1_Intro, Galar_Rota9_EventScript_T1_Lose
	msgbox Galar_Rota9_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota9_EventScript_T1_Intro::
	.string "Dizem que uma lenda dorme nesta região.$"

Galar_Rota9_EventScript_T1_Lose::
	.string "Quem dormiu no ponto fui eu.$"

Galar_Rota9_EventScript_T1_After::
	.string "Se ela acordar, eu quero estar perto.$"

Galar_Rota9_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA9_T2, Galar_Rota9_EventScript_T2_Intro, Galar_Rota9_EventScript_T2_Lose
	msgbox Galar_Rota9_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota9_EventScript_T2_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Galar_Rota9_EventScript_T2_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Galar_Rota9_EventScript_T2_After::
	.string "Fica mais um pouquinho?$"

Galar_Rota9_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA9_T3, Galar_Rota9_EventScript_T3_Intro, Galar_Rota9_EventScript_T3_Lose
	msgbox Galar_Rota9_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota9_EventScript_T3_Intro::
	.string "O segredo é respirar fundo.$"

Galar_Rota9_EventScript_T3_Lose::
	.string "Fiquei sem ar!$"

Galar_Rota9_EventScript_T3_After::
	.string "Inspira... expira... perde... aprende.$"

Galar_Rota9_EventScript_LegendZamazenta_Hero::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Rota9_EventScript_LegendZamazenta_Hero_Asleep
	setwildbattle SPECIES_ZAMAZENTA_HERO, 64
	waitse
	playmoncry SPECIES_ZAMAZENTA_HERO, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Galar_Rota9_EventScript_LegendZamazenta_Hero_Fainted
	setflag FLAG_GALAR_HIDE_ZAMAZENTA_HERO
	release
	end

Galar_Rota9_EventScript_LegendZamazenta_Hero_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_GALAR_HIDE_ZAMAZENTA_HERO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Galar_Rota9_EventScript_LegendZamazenta_Hero_Asleep::
	msgbox Galar_Rota9_EventScript_LegendZamazenta_Hero_Text, MSGBOX_DEFAULT
	release
	end

Galar_Rota9_EventScript_LegendZamazenta_Hero_Text::
	.string "Um lobo vermelho fecha a passagem com o\n"
	.string "corpo. Ele não ataca. Ele protege.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Galar_Rota9_EventScript_Item1::
	finditem ITEM_NEVERMELTICE
	end

Galar_Rota9_EventScript_Item2::
	finditem ITEM_ABILITY_CAPSULE
	end

Galar_Rota9_EventScript_TaleReiCoroa::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Rota9_EventScript_TaleReiCoroa_Asleep
	goto_if_unset FLAG_GALAR_RIFT_GLASTRIER, Galar_Rota9_EventScript_TaleReiCoroa_0
	goto_if_unset FLAG_GALAR_RIFT_SPECTRIER, Galar_Rota9_EventScript_TaleReiCoroa_1
	goto_if_unset FLAG_GALAR_RIFT_CALYREX, Galar_Rota9_EventScript_TaleReiCoroa_2
	msgbox Galar_Rota9_EventScript_TaleReiCoroa_Empty, MSGBOX_DEFAULT
	release
	end

Galar_Rota9_EventScript_TaleReiCoroa_Asleep::
	msgbox Galar_Rota9_EventScript_TaleReiCoroa_Hint, MSGBOX_DEFAULT
	release
	end

Galar_Rota9_EventScript_TaleReiCoroa_0::
	bufferspeciesname STR_VAR_1, SPECIES_GLASTRIER
	msgbox Galar_Rota9_EventScript_TaleReiCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_GLASTRIER, 68
	playmoncry SPECIES_GLASTRIER, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_GLASTRIER
	release
	end

Galar_Rota9_EventScript_TaleReiCoroa_1::
	bufferspeciesname STR_VAR_1, SPECIES_SPECTRIER
	msgbox Galar_Rota9_EventScript_TaleReiCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_SPECTRIER, 68
	playmoncry SPECIES_SPECTRIER, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_SPECTRIER
	release
	end

Galar_Rota9_EventScript_TaleReiCoroa_2::
	bufferspeciesname STR_VAR_1, SPECIES_CALYREX
	msgbox Galar_Rota9_EventScript_TaleReiCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_CALYREX, 68
	playmoncry SPECIES_CALYREX, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_CALYREX
	setflag FLAG_GALAR_TALE_REICOROA
	release
	end

Galar_Rota9_EventScript_TaleReiCoroa_Text::
	.string "Marcas de casco e uma coroa de broto na\n"
	.string "neve. É o {STR_VAR_1}! Quer enfrentar?$"

Galar_Rota9_EventScript_TaleReiCoroa_Hint::
	.string "Uma estátua de um rei pequeno com uma\n"
	.string "cabeça enorme. Falta o cavalo.$"

Galar_Rota9_EventScript_TaleReiCoroa_Empty::
	.string "A estátua sorri. O rei e os cavalos têm\n"
	.string "um reino novo.$"

