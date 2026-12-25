Galar_Bosque_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Bosque_OnTransition
	.byte 0

Galar_Bosque_OnTransition::
	call Galar_Bosque_ShowHerois
	end

Galar_Bosque_EventScript_Sign1::
	msgbox Galar_Bosque_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Bosque_EventScript_Sign1_Text::
	.string "BOSQUE BRILHANTE\p"
	.string "Toque nos cogumelos para ver o caminho.$"

Galar_Bosque_EventScript_Rival::
	lock
	faceplayer
	msgbox Galar_Bosque_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_RIVAL_2, Galar_Bosque_EventScript_Rival_Lose
	msgbox Galar_Bosque_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_BLAZIKENITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Bosque_EventScript_Rival_Intro::
	.string "HOP: O BEDE disse que eu envergonho o\n"
	.string "meu irmão.\p"
	.string "Troquei o time todo... e perdi mais ainda.\n"
	.string "O que eu faço?$"

Galar_Bosque_EventScript_Rival_Lose::
	.string "HOP: Ainda não...$"

Galar_Bosque_EventScript_Rival_After::
	.string "HOP: Já sei: eu volto com a WOOLOO. Foi\n"
	.string "com ela que tudo começou. Fica com isto!$"

Galar_Bosque_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_BOSQUE_T1, Galar_Bosque_EventScript_T1_Intro, Galar_Bosque_EventScript_T1_Lose
	msgbox Galar_Bosque_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Bosque_EventScript_T1_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Galar_Bosque_EventScript_T1_Lose::
	.string "Um dia. Hoje não.$"

Galar_Bosque_EventScript_T1_After::
	.string "Deixa um lugar para mim lá.$"

Galar_Bosque_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_BOSQUE_T2, Galar_Bosque_EventScript_T2_Intro, Galar_Bosque_EventScript_T2_Lose
	msgbox Galar_Bosque_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Bosque_EventScript_T2_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Galar_Bosque_EventScript_T2_Lose::
	.string "A regra não falava em perder.$"

Galar_Bosque_EventScript_T2_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Galar_Bosque_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_BOSQUE_T3, Galar_Bosque_EventScript_T3_Intro, Galar_Bosque_EventScript_T3_Lose
	msgbox Galar_Bosque_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Bosque_EventScript_T3_Intro::
	.string "Quero um retrato da minha vitória!$"

Galar_Bosque_EventScript_T3_Lose::
	.string "Pode apagar essa foto.$"

Galar_Bosque_EventScript_T3_After::
	.string "Fica a foto da amizade, então.$"

Galar_Bosque_EventScript_LegendZacian_Hero::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Bosque_EventScript_LegendZacian_Hero_Asleep
	setwildbattle SPECIES_ZACIAN_HERO, 64
	waitse
	playmoncry SPECIES_ZACIAN_HERO, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Galar_Bosque_EventScript_LegendZacian_Hero_Fainted
	setflag FLAG_GALAR_HIDE_ZACIAN_HERO
	release
	end

Galar_Bosque_EventScript_LegendZacian_Hero_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_GALAR_HIDE_ZACIAN_HERO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Galar_Bosque_EventScript_LegendZacian_Hero_Asleep::
	msgbox Galar_Bosque_EventScript_LegendZacian_Hero_Text, MSGBOX_DEFAULT
	release
	end

Galar_Bosque_EventScript_LegendZacian_Hero_Text::
	.string "A neblina abre. Uma loba azul olha para\n"
	.string "trás, esperando.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Galar_Bosque_EventScript_Item1::
	finditem ITEM_BIG_MUSHROOM
	end

Galar_Bosque_EventScript_Item2::
	finditem ITEM_DUSK_STONE
	end

Galar_Bosque_ShowHerois::
	goto_if_set FLAG_GALAR_TALE_HEROIS, Galar_Bosque_HideHerois
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Bosque_HideHerois
	clearflag FLAG_TEMP_14
	return

Galar_Bosque_HideHerois::
	setflag FLAG_TEMP_14
	return

Galar_Bosque_EventScript_TaleHerois::
	lock
	faceplayer
	msgbox Galar_Bosque_EventScript_TaleHerois_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_HEROIS, Galar_Bosque_EventScript_TaleHerois_F1
	msgbox Galar_Bosque_EventScript_TaleHerois_F1_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_TALE_HEROIS, Galar_Bosque_EventScript_TaleHerois_F1_Lose
Galar_Bosque_EventScript_TaleHerois_F1::
	goto_if_defeated TRAINER_GALAR_TALE_HEROIS_2, Galar_Bosque_EventScript_TaleHerois_F2
	msgbox Galar_Bosque_EventScript_TaleHerois_F2_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_TALE_HEROIS_2, Galar_Bosque_EventScript_TaleHerois_F2_Lose
Galar_Bosque_EventScript_TaleHerois_F2::
	giveitem ITEM_BIG_NUGGET, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Bosque_EventScript_TaleHerois_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_HEROIS
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Bosque_EventScript_TaleHerois_Text::
	.string "SORDWARD: Nós somos SORDWARD e\n"
	.string "SHIELBERT, netos dos reis de GALAR!\p"
	.string "Que história é essa de que os heróis\n"
	.string "eram dois CACHORROS? Que ultraje!\p"
	.string "Vamos provar que eles são feras, e nós,\n"
	.string "reis!$"

Galar_Bosque_EventScript_TaleHerois_F1_Intro::
	.string "SORDWARD: Em guarda, plebeu!$"

Galar_Bosque_EventScript_TaleHerois_F1_Lose::
	.string "SORDWARD: A minha linhagem!$"

Galar_Bosque_EventScript_TaleHerois_F2_Intro::
	.string "SHIELBERT: Agora comigo! Com MAIS\n"
	.string "cabelo!$"

Galar_Bosque_EventScript_TaleHerois_F2_Lose::
	.string "SHIELBERT: O meu topete!$"

Galar_Bosque_EventScript_TaleHerois_After::
	.string "SONIA: Eles pediram desculpa. O cabelo\n"
	.string "deles, não.\p"
	.string "Os lobos estão mais calmos agora. Acho\n"
	.string "que esperam por você, na neblina.$"

