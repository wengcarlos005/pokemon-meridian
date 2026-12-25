Hisui_Charco2_MapScripts::
	.byte 0

Hisui_Charco2_EventScript_Sign1::
	msgbox Hisui_Charco2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Charco2_EventScript_Sign1_Text::
	.string "BREJO DA LUA\p"
	.string "Em noite de lua cheia, fique em casa.$"

Hisui_Charco2_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CHARCO2_T1, Hisui_Charco2_EventScript_T1_Intro, Hisui_Charco2_EventScript_T1_Lose
	msgbox Hisui_Charco2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco2_EventScript_T1_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Hisui_Charco2_EventScript_T1_Lose::
	.string "Então conta mesmo assim?$"

Hisui_Charco2_EventScript_T1_After::
	.string "Amizade? Só isso? Uau.$"

Hisui_Charco2_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CHARCO2_T2, Hisui_Charco2_EventScript_T2_Intro, Hisui_Charco2_EventScript_T2_Lose
	msgbox Hisui_Charco2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco2_EventScript_T2_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Hisui_Charco2_EventScript_T2_Lose::
	.string "Só não correm da derrota...$"

Hisui_Charco2_EventScript_T2_After::
	.string "Tênis novos, bolhas novas.$"

Hisui_Charco2_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CHARCO2_T3, Hisui_Charco2_EventScript_T3_Intro, Hisui_Charco2_EventScript_T3_Lose
	msgbox Hisui_Charco2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco2_EventScript_T3_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Hisui_Charco2_EventScript_T3_Lose::
	.string "A notícia é que eu perdi.$"

Hisui_Charco2_EventScript_T3_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Hisui_Charco2_EventScript_T4::
	trainerbattle_single TRAINER_HISUI_CHARCO2_T4, Hisui_Charco2_EventScript_T4_Intro, Hisui_Charco2_EventScript_T4_Lose
	msgbox Hisui_Charco2_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Hisui_Charco2_EventScript_T4_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Hisui_Charco2_EventScript_T4_Lose::
	.string "Que palavras duras!$"

Hisui_Charco2_EventScript_T4_After::
	.string "Obrigado pela força. Literalmente.$"

Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Asleep
	setwildbattle SPECIES_URSALUNA_BLOODMOON, 49
	waitse
	playmoncry SPECIES_URSALUNA_BLOODMOON, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Fainted
	setflag FLAG_HISUI_HIDE_URSALUNA_BLOODMOON
	release
	end

Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_URSALUNA_BLOODMOON
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Asleep::
	msgbox Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Charco2_EventScript_LegendUrsaluna_Bloodmoon_Text::
	.string "Um olho vermelho, uma lua vermelha. O\n"
	.string "chão já foi pisado por ele.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Hisui_Charco2_EventScript_Item1::
	finditem ITEM_MOON_STONE
	end

Hisui_Charco2_EventScript_Item2::
	finditem ITEM_LIFE_ORB
	end

