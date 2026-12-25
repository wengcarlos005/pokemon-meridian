Sinnoh_Rota223_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Rota223_OnTransition
	.byte 0

Sinnoh_Rota223_OnTransition::
	call Sinnoh_Rota223_ShowMonteDuro
	end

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

Sinnoh_Rota223_EventScript_Item1::
	finditem ITEM_PP_MAX
	end

Sinnoh_Rota223_EventScript_Item2::
	finditem ITEM_DRACO_PLATE
	end

Sinnoh_Rota223_ShowMonteDuro::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota223_HideMonteDuro
	clearflag FLAG_TEMP_14
	return

Sinnoh_Rota223_HideMonteDuro::
	setflag FLAG_TEMP_14
	return

Sinnoh_Rota223_EventScript_TaleMonteDuro::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_TALE_MONTEDURO, Sinnoh_Rota223_EventScript_TaleMonteDuro_Done
	msgbox Sinnoh_Rota223_EventScript_TaleMonteDuro_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Sinnoh_Rota223_EventScript_TaleMonteDuro_Go
Sinnoh_Rota223_EventScript_TaleMonteDuro_Done::
	msgbox Sinnoh_Rota223_EventScript_TaleMonteDuro_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Sinnoh_Rota223_EventScript_TaleMonteDuro_Go::
	closemessage
	setdynamicwarp MAP_SINNOH_ROTA223, 19, 12
	warp MAP_SINNOH_ROTA223_MONTE_DURO, 7, 16
	waitstate
	release
	end

Sinnoh_Rota223_EventScript_TaleMonteDuro_Text::
	.string "BUCK: E aí, CAMPEÃO! Eu sou o BUCK,\n"
	.string "caçador de tesouros!\p"
	.string "O doutor CHARON, que sobrou da EQUIPE\n"
	.string "GALÁCTICA, roubou a PEDRA DE MAGMA de\l"
	.string "um vulcão, o MONTE DURO. O vulcão\l"
	.string "acordou furioso!\p"
	.string "Eu tenho barco. Vamos lá?$"

Sinnoh_Rota223_EventScript_TaleMonteDuro_Again::
	.string "BUCK: Quer voltar ao MONTE DURO?$"

Sinnoh_Rota223_EventScript_TaleFlores::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota223_EventScript_TaleFlores_Asleep
	goto_if_unset FLAG_SINNOH_RIFT_SHAYMIN_LAND, Sinnoh_Rota223_EventScript_TaleFlores_0
	msgbox Sinnoh_Rota223_EventScript_TaleFlores_Empty, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota223_EventScript_TaleFlores_Asleep::
	msgbox Sinnoh_Rota223_EventScript_TaleFlores_Hint, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota223_EventScript_TaleFlores_0::
	bufferspeciesname STR_VAR_1, SPECIES_SHAYMIN_LAND
	msgbox Sinnoh_Rota223_EventScript_TaleFlores_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_SHAYMIN_LAND, 69
	playmoncry SPECIES_SHAYMIN_LAND, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_SINNOH_RIFT_SHAYMIN_LAND
	setflag FLAG_SINNOH_TALE_FLORES
	release
	end

Sinnoh_Rota223_EventScript_TaleFlores_Text::
	.string "Uma moita de flores cor-de-rosa...\n"
	.string "respirou! É o {STR_VAR_1}! Quer dizer\l"
	.string "obrigado a ele?$"

Sinnoh_Rota223_EventScript_TaleFlores_Hint::
	.string "Aqui nada cresce. Um viajante plantou\n"
	.string "uma GRACÍDEA e escreveu: volto quando\l"
	.string "for CAMPEÃO.$"

Sinnoh_Rota223_EventScript_TaleFlores_Empty::
	.string "O campo inteiro está florido.$"

