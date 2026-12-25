Sinnoh_Rota218_MapScripts::
	.byte 0

Sinnoh_Rota218_EventScript_Sign1::
	msgbox Sinnoh_Rota218_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota218_EventScript_Sign1_Text::
	.string "ROTA 218\p"
	.string "Oeste: CANALAVE$"

Sinnoh_Rota218_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T1, Sinnoh_Rota218_EventScript_T1_Intro, Sinnoh_Rota218_EventScript_T1_Lose
	msgbox Sinnoh_Rota218_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T1_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Sinnoh_Rota218_EventScript_T1_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Sinnoh_Rota218_EventScript_T1_After::
	.string "Página doze: você, sorrindo.$"

Sinnoh_Rota218_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T2, Sinnoh_Rota218_EventScript_T2_Intro, Sinnoh_Rota218_EventScript_T2_Lose
	msgbox Sinnoh_Rota218_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T2_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Sinnoh_Rota218_EventScript_T2_Lose::
	.string "Era uma POKé BALL. Seis.$"

Sinnoh_Rota218_EventScript_T2_After::
	.string "Eu devia contar antes de falar.$"

Sinnoh_Rota218_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T3, Sinnoh_Rota218_EventScript_T3_Intro, Sinnoh_Rota218_EventScript_T3_Lose
	msgbox Sinnoh_Rota218_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T3_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Sinnoh_Rota218_EventScript_T3_Lose::
	.string "Ele não contou que era você.$"

Sinnoh_Rota218_EventScript_T3_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Sinnoh_Rota218_EventScript_Item1::
	finditem ITEM_SPLASH_PLATE
	end

Sinnoh_Rota218_EventScript_Item2::
	finditem ITEM_DUSK_STONE
	end

Sinnoh_Rota218_EventScript_TaleLuaCheia::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota218_EventScript_TaleLuaCheia_Asleep
	goto_if_unset FLAG_SINNOH_RIFT_CRESSELIA, Sinnoh_Rota218_EventScript_TaleLuaCheia_0
	msgbox Sinnoh_Rota218_EventScript_TaleLuaCheia_Empty, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaCheia_Asleep::
	msgbox Sinnoh_Rota218_EventScript_TaleLuaCheia_Hint, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaCheia_0::
	bufferspeciesname STR_VAR_1, SPECIES_CRESSELIA
	msgbox Sinnoh_Rota218_EventScript_TaleLuaCheia_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_CRESSELIA, 69
	playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_SINNOH_RIFT_CRESSELIA
	setflag FLAG_SINNOH_TALE_LUACHEIA
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaCheia_Text::
	.string "Penas de luz caem devagar sobre a água.\n"
	.string "É a {STR_VAR_1}! Quer chegar mais\l"
	.string "perto?$"

Sinnoh_Rota218_EventScript_TaleLuaCheia_Hint::
	.string "Um marinheiro escreveu na pedra: o meu\n"
	.string "filho não acorda há dias. Só uma PENA\l"
	.string "LUNAR pode ajudar.$"

Sinnoh_Rota218_EventScript_TaleLuaCheia_Empty::
	.string "O menino de CANALAVE acordou, dizem.\n"
	.string "Sonhou com a lua.$"

Sinnoh_Rota218_EventScript_TaleLuaNova::
	lock
	goto_if_unset FLAG_SINNOH_TALE_LUACHEIA, Sinnoh_Rota218_EventScript_TaleLuaNova_Asleep
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota218_EventScript_TaleLuaNova_Asleep
	goto_if_unset FLAG_SINNOH_RIFT_DARKRAI, Sinnoh_Rota218_EventScript_TaleLuaNova_0
	msgbox Sinnoh_Rota218_EventScript_TaleLuaNova_Empty, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaNova_Asleep::
	msgbox Sinnoh_Rota218_EventScript_TaleLuaNova_Hint, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaNova_0::
	bufferspeciesname STR_VAR_1, SPECIES_DARKRAI
	msgbox Sinnoh_Rota218_EventScript_TaleLuaNova_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_DARKRAI, 69
	playmoncry SPECIES_DARKRAI, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_SINNOH_RIFT_DARKRAI
	setflag FLAG_SINNOH_TALE_LUANOVA
	release
	end

Sinnoh_Rota218_EventScript_TaleLuaNova_Text::
	.string "Aqui a sombra é mais escura do que\n"
	.string "devia. É o {STR_VAR_1}! Quer enfrentar o\l"
	.string "pesadelo?$"

Sinnoh_Rota218_EventScript_TaleLuaNova_Hint::
	.string "A sombra desta pedra não acompanha o\n"
	.string "sol. É melhor não olhar muito.$"

Sinnoh_Rota218_EventScript_TaleLuaNova_Empty::
	.string "É só uma pedra com a sombra no lugar\n"
	.string "certo.$"

