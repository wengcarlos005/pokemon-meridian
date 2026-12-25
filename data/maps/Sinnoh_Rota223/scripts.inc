Sinnoh_Rota223_MapScripts::
	.byte 0

Sinnoh_Rota223_EventScript_Sign1::
	msgbox Sinnoh_Rota223_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota223_EventScript_Sign1_Text::
	.string "ROTA 223\p"
	.string "O último trecho. Norte: LIGA POKéMON$"

Sinnoh_Rota223_EventScript_Rival::
	lock
	faceplayer
	msgbox Sinnoh_Rota223_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SINNOH_RIVAL_3, Sinnoh_Rota223_EventScript_Rival_Lose
	msgbox Sinnoh_Rota223_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota223_EventScript_Rival_Intro::
	.string "BARRY: O meu pai é da TORRE DE BATALHA,\n"
	.string "sabia? Eu vou passar ele. Mas antes,\l"
	.string "você!$"

Sinnoh_Rota223_EventScript_Rival_Lose::
	.string "BARRY: Dez milhões de multa... para mim.$"

Sinnoh_Rota223_EventScript_Rival_After::
	.string "BARRY: Vai lá. Se você perder, a multa\n"
	.string "volta!$"

Sinnoh_Rota223_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA223_T1, Sinnoh_Rota223_EventScript_T1_Intro, Sinnoh_Rota223_EventScript_T1_Lose
	msgbox Sinnoh_Rota223_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota223_EventScript_T1_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Sinnoh_Rota223_EventScript_T1_Lose::
	.string "Agora sim, vou dormir.$"

Sinnoh_Rota223_EventScript_T1_After::
	.string "Zzz... mais uma... zzz...$"

Sinnoh_Rota223_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA223_T2, Sinnoh_Rota223_EventScript_T2_Intro, Sinnoh_Rota223_EventScript_T2_Lose
	msgbox Sinnoh_Rota223_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota223_EventScript_T2_Intro::
	.string "Eu nunca vi essa tática nos livros.$"

Sinnoh_Rota223_EventScript_T2_Lose::
	.string "Vou ter que comprar outro livro.$"

Sinnoh_Rota223_EventScript_T2_After::
	.string "Capítulo um: não subestime viajantes.$"

Sinnoh_Rota223_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA223_T3, Sinnoh_Rota223_EventScript_T3_Intro, Sinnoh_Rota223_EventScript_T3_Lose
	msgbox Sinnoh_Rota223_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota223_EventScript_T3_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Sinnoh_Rota223_EventScript_T3_Lose::
	.string "E agora a batalha.$"

Sinnoh_Rota223_EventScript_T3_After::
	.string "Se achar um chapéu, é meu.$"

Sinnoh_Rota223_EventScript_LegendGiratina::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota223_EventScript_LegendGiratina_Asleep
	setwildbattle SPECIES_GIRATINA, 65
	waitse
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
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
	setflag FLAG_SINNOH_HIDE_GIRATINA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Sinnoh_Rota223_EventScript_LegendGiratina_Asleep::
	msgbox Sinnoh_Rota223_EventScript_LegendGiratina_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota223_EventScript_LegendGiratina_Text::
	.string "A sua sombra na água se mexe sozinha.\n"
	.string "Do outro lado, alguém olha.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Sinnoh_Rota223_EventScript_Item1::
	finditem ITEM_PP_MAX
	end

Sinnoh_Rota223_EventScript_Item2::
	finditem ITEM_DRACO_PLATE
	end

