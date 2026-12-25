Route109_SeashoreHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route109_SeashoreHouse_OnTransition
	.byte 0

Route109_SeashoreHouse_OnTransition:
	setflag FLAG_LANDMARK_SEASHORE_HOUSE
	end

Route109_SeashoreHouse_EventScript_Owner::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_6_SODA_POP, Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop
	goto_if_set FLAG_DEFEATED_SEASHORE_HOUSE, Route109_SeashoreHouse_EventScript_DefeatedTrainers
	goto_if_set FLAG_TEMP_2, Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction
	msgbox Route109_SeashoreHouse_Text_SeashoreHouseIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_2
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction::
	msgbox Route109_SeashoreHouse_Text_ShowMeSomeHotMatches, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_DefeatedTrainers::
	msgbox Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles, MSGBOX_DEFAULT
	giveitem ITEM_SODA_POP, 6
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	setflag FLAG_RECEIVED_6_SODA_POP
	release
	end

Route109_SeashoreHouse_EventScript_BagFull::
	msgbox Route109_SeashoreHouse_Text_BagFull, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop::
	showmoneybox 0, 0
	msgbox Route109_SeashoreHouse_Text_WantToBuySodaPop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route109_SeashoreHouse_EventScript_BuySodaPop
	msgbox Route109_SeashoreHouse_Text_ThatsTooBad, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_BuySodaPop::
	checkmoney 300
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughMoney
	checkitemspace ITEM_SODA_POP
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughSpace
	msgbox Route109_SeashoreHouse_Text_HereYouGo, MSGBOX_DEFAULT
	removemoney 300
	updatemoneybox
.if OW_SHOW_ITEM_DESCRIPTIONS != OW_ITEM_DESCRIPTIONS_OFF
	hidemoneybox
	giveitem ITEM_SODA_POP
.else
	giveitem ITEM_SODA_POP
	hidemoneybox
.endif
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughMoney::
	msgbox Route109_SeashoreHouse_Text_NotEnoughMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughSpace::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_Dwayne::
	trainerbattle_single TRAINER_DWAYNE, Route109_SeashoreHouse_Text_DwayneIntro, Route109_SeashoreHouse_Text_DwayneDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_DwaynePostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Johanna::
	trainerbattle_single TRAINER_JOHANNA, Route109_SeashoreHouse_Text_JohannaIntro, Route109_SeashoreHouse_Text_JohannaDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_JohannaPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Simon::
	trainerbattle_single TRAINER_SIMON, Route109_SeashoreHouse_Text_SimonIntro, Route109_SeashoreHouse_Text_SimonDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_SimonPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_CheckTrainersCompletion::
	goto_if_not_defeated TRAINER_DWAYNE, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_JOHANNA, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_SIMON, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	setflag FLAG_DEFEATED_SEASHORE_HOUSE
	release
	end

Route109_SeashoreHouse_EventScript_TrainersNotCompleted::
	release
	end

Route109_SeashoreHouse_Text_SeashoreHouseIntro:
	.string "Sou o dono da CASA DA PRAIA. Mas pode\n"
	.string "me chamar de SR. MAR!\p"
	.string "O que mais amo é ver batalhas POKéMON\n"
	.string "quentes.\p"
	.string "Mostre que seu coração queima!\p"
	.string "Se vencer todos os TREINADORES daqui,\n"
	.string "recompenso seu esforço.$"

Route109_SeashoreHouse_Text_ShowMeSomeHotMatches:
	.string "Quero ver batalhas quentes!\p"
	.string "É só por isso que tenho esta CASA DA\n"
	.string "PRAIA!$"

Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles:
	.string "Você está pegando fogo! Que batalhas!\n"
	.string "Estou mais do que satisfeito!\p"
	.string "Para agradecer por tanto calor, quero\n"
	.string "que leve isto.\p"
	.string "Meia dúzia de garrafas de SODA POP!$"

Route109_SeashoreHouse_Text_BagFull:
	.string "Ah, mas, ei, sua BOLSA está lotada. Eu\n"
	.string "guardo para você.$"

Route109_SeashoreHouse_Text_WantToBuySodaPop:
	.string "Quer comprar SODA POP? Os POKéMON\n"
	.string "adoram!\p"
	.string "Só ¥300 a garrafa! Compre!$"

Route109_SeashoreHouse_Text_HereYouGo:
	.string "Aqui está!$"

Route109_SeashoreHouse_Text_NotEnoughMoney:
	.string "Seu dinheiro não dá.$"

Route109_SeashoreHouse_Text_ThatsTooBad:
	.string "Não? Que pena.$"

Route109_SeashoreHouse_Text_DwayneIntro:
	.string "Se procura batalha na CASA DA PRAIA,\n"
	.string "não vai achar TREINADOR mais quente\l"
	.string "que eu!$"

Route109_SeashoreHouse_Text_DwayneDefeated:
	.string "Que batalha quente! Aceito essa\n"
	.string "derrota, amigo!$"

Route109_SeashoreHouse_Text_DwaynePostBattle:
	.string "Sempre que estou em SLATEPORT, curto\n"
	.string "batalhas quentes e SODA POP gelada!$"

Route109_SeashoreHouse_Text_JohannaIntro:
	.string "Batalha sem graça não vale o esforço.\p"
	.string "São as batalhas ardentes que\n"
	.string "fortalecem TREINADORES e POKéMON!$"

Route109_SeashoreHouse_Text_JohannaDefeated:
	.string "Que quente!$"

Route109_SeashoreHouse_Text_JohannaPostBattle:
	.string "Ufa, que sede. Acho que vou tomar uma\n"
	.string "SODA POP.$"

Route109_SeashoreHouse_Text_SimonIntro:
	.string "Vou mostrar como meus POKéMON são\n"
	.string "ótimos, mas não vá chorar!$"

Route109_SeashoreHouse_Text_SimonDefeated:
	.string "…Perdi, mas não vou chorar…$"

Route109_SeashoreHouse_Text_SimonPostBattle:
	.string "Se um POKéMON meu soubesse me levar\n"
	.string "nas costas pela água, eu largaria esta\l"
	.string "boia.$"

