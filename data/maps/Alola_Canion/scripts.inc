Alola_Canion_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Canion_OnTransition
	.byte 0

Alola_Canion_OnTransition::
	call Alola_Canion_ShowAltar
	end

Alola_Canion_EventScript_Sign1::
	msgbox Alola_Canion_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Canion_EventScript_Sign1_Text::
	.string "GRANDE CANIÃO DE PONI\p"
	.string "Aqui o eco responde outra coisa.$"

Alola_Canion_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_CANION_T1, Alola_Canion_EventScript_T1_Intro, Alola_Canion_EventScript_T1_Lose
	msgbox Alola_Canion_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Canion_EventScript_T1_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Alola_Canion_EventScript_T1_Lose::
	.string "Ela vai ficar sabendo disso.$"

Alola_Canion_EventScript_T1_After::
	.string "Ela pediu para você visitar um dia.$"

Alola_Canion_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_CANION_T2, Alola_Canion_EventScript_T2_Intro, Alola_Canion_EventScript_T2_Lose
	msgbox Alola_Canion_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Canion_EventScript_T2_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Alola_Canion_EventScript_T2_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Alola_Canion_EventScript_T2_After::
	.string "Página doze: você, sorrindo.$"

Alola_Canion_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_CANION_T3, Alola_Canion_EventScript_T3_Intro, Alola_Canion_EventScript_T3_Lose
	msgbox Alola_Canion_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Canion_EventScript_T3_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Alola_Canion_EventScript_T3_Lose::
	.string "Só não correm da derrota...$"

Alola_Canion_EventScript_T3_After::
	.string "Tênis novos, bolhas novas.$"

Alola_Canion_EventScript_LegendNecrozma::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Canion_EventScript_LegendNecrozma_Asleep
	setwildbattle SPECIES_NECROZMA, 59
	waitse
	playmoncry SPECIES_NECROZMA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Canion_EventScript_LegendNecrozma_Fainted
	setflag FLAG_ALOLA_HIDE_NECROZMA
	release
	end

Alola_Canion_EventScript_LegendNecrozma_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_NECROZMA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Canion_EventScript_LegendNecrozma_Asleep::
	msgbox Alola_Canion_EventScript_LegendNecrozma_Text, MSGBOX_DEFAULT
	release
	end

Alola_Canion_EventScript_LegendNecrozma_Text::
	.string "Um cristal negro engole a luz da sua\n"
	.string "lanterna. Ele tem fome de sol.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Alola_Canion_EventScript_Item1::
	finditem ITEM_DRAGON_FANG
	end

Alola_Canion_EventScript_Item2::
	finditem ITEM_METAL_COAT
	end

Alola_Canion_EventScript_Item3::
	finditem ITEM_RARE_CANDY
	end

Alola_Canion_ShowAltar::
	goto_if_unset FLAG_ALOLA_TALE_AETHER, Alola_Canion_HideAltar
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Alola_Canion_HideAltar
	clearflag FLAG_TEMP_14
	return

Alola_Canion_HideAltar::
	setflag FLAG_TEMP_14
	return

Alola_Canion_EventScript_TaleAltar::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_TALE_ALTAR, Alola_Canion_EventScript_TaleAltar_Done
	msgbox Alola_Canion_EventScript_TaleAltar_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Alola_Canion_EventScript_TaleAltar_Go
Alola_Canion_EventScript_TaleAltar_Done::
	msgbox Alola_Canion_EventScript_TaleAltar_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Alola_Canion_EventScript_TaleAltar_Go::
	closemessage
	setdynamicwarp MAP_ALOLA_CANION, 14, 8
	warp MAP_ALOLA_CANION_ALTAR, 6, 11
	waitstate
	release
	end

Alola_Canion_EventScript_TaleAltar_Text::
	.string "LILLIE: Eu trouxe as duas FLAUTAS. A\n"
	.string "HAPU me ensinou a tocar.\p"
	.string "No ALTAR, se o sol e a lua ouvirem, o\n"
	.string "NEBBY vai acordar... e nos levar até a\l"
	.string "mamãe.\p"
	.string "Eu cortei o cabelo... digo, prendi! Força\n"
	.string "total! Vamos?$"

Alola_Canion_EventScript_TaleAltar_Again::
	.string "LILLIE: Vamos ao ALTAR outra vez?$"

