Alola_Rota13_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Rota13_OnTransition
	.byte 0

Alola_Rota13_OnTransition::
	call Alola_Rota13_ShowNulo
	end

Alola_Rota13_EventScript_Sign1::
	msgbox Alola_Rota13_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota13_EventScript_Sign1_Text::
	.string "ROTA 13\p"
	.string "Norte: PONI, a ilha quase vazia$"

Alola_Rota13_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T1, Alola_Rota13_EventScript_T1_Intro, Alola_Rota13_EventScript_T1_Lose
	msgbox Alola_Rota13_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T1_Intro::
	.string "Ei! Olho no olho é desafio!$"

Alola_Rota13_EventScript_T1_Lose::
	.string "Vou andar olhando para o chão.$"

Alola_Rota13_EventScript_T1_After::
	.string "Achei uma moeda assim, uma vez.$"

Alola_Rota13_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T2, Alola_Rota13_EventScript_T2_Intro, Alola_Rota13_EventScript_T2_Lose
	msgbox Alola_Rota13_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T2_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Alola_Rota13_EventScript_T2_Lose::
	.string "A notícia é que eu perdi.$"

Alola_Rota13_EventScript_T2_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Alola_Rota13_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T3, Alola_Rota13_EventScript_T3_Intro, Alola_Rota13_EventScript_T3_Lose
	msgbox Alola_Rota13_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T3_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Alola_Rota13_EventScript_T3_Lose::
	.string "Agora sim, vou dormir.$"

Alola_Rota13_EventScript_T3_After::
	.string "Zzz... mais uma... zzz...$"

Alola_Rota13_EventScript_LegendTapu_Fini::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Alola_Rota13_EventScript_LegendTapu_Fini_Asleep
	setwildbattle SPECIES_TAPU_FINI, 53
	waitse
	playmoncry SPECIES_TAPU_FINI, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Rota13_EventScript_LegendTapu_Fini_Fainted
	setflag FLAG_ALOLA_HIDE_TAPU_FINI
	release
	end

Alola_Rota13_EventScript_LegendTapu_Fini_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_TAPU_FINI
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Rota13_EventScript_LegendTapu_Fini_Asleep::
	msgbox Alola_Rota13_EventScript_LegendTapu_Fini_Text, MSGBOX_DEFAULT
	release
	end

Alola_Rota13_EventScript_LegendTapu_Fini_Text::
	.string "A névoa cobre o mar e, dentro dela, a dor\n"
	.string "passa.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Alola_Rota13_EventScript_Item1::
	finditem ITEM_MYSTIC_WATER
	end

Alola_Rota13_EventScript_Item2::
	finditem ITEM_BIG_NUGGET
	end

Alola_Rota13_ShowNulo::
	goto_if_set FLAG_ALOLA_TALE_NULO, Alola_Rota13_HideNulo
	goto_if_unset FLAG_ALOLA_TALE_AETHER, Alola_Rota13_HideNulo
	clearflag FLAG_TEMP_14
	return

Alola_Rota13_HideNulo::
	setflag FLAG_TEMP_14
	return

Alola_Rota13_EventScript_TaleNulo::
	lock
	faceplayer
	msgbox Alola_Rota13_EventScript_TaleNulo_Text, MSGBOX_DEFAULT
	givemon SPECIES_TYPE_NULL, 649
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Rota13_EventScript_TaleNulo_Got0
	waitmessage
	waitfanfare
	msgbox Alola_Rota13_EventScript_TaleNulo_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_NULO
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Rota13_EventScript_TaleNulo_Text::
	.string "GLADION: Eu procurei nos arquivos da\n"
	.string "AETHER. Fizeram TRÊS deles.\p"
	.string "O meu tem a mim. Este aqui nunca teve\n"
	.string "ninguém.\p"
	.string "Você ensina a ele o que é um amigo?$"

Alola_Rota13_EventScript_TaleNulo_After::
	.string "GLADION: Quando ele confiar em você, a\n"
	.string "máscara vai quebrar sozinha. Você vai\l"
	.string "ver.$"

Alola_Rota13_EventScript_TaleNulo_Got0::
	.string "{PLAYER} recebeu TYPE!$"

