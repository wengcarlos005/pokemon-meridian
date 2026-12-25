Hisui_Lago_Gym_MapScripts::
	.byte 0

Hisui_Lago_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_LAGO_GYM_T1, Hisui_Lago_Gym_EventScript_T1_Intro, Hisui_Lago_Gym_EventScript_T1_Lose
	msgbox Hisui_Lago_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Lago_Gym_EventScript_T1_Intro::
	.string "O meu time é pequeno, mas é família.$"

Hisui_Lago_Gym_EventScript_T1_Lose::
	.string "A família precisa de descanso.$"

Hisui_Lago_Gym_EventScript_T1_After::
	.string "Ninguém fica para trás. Nunca.$"

Hisui_Lago_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_LAGO_GYM_T2, Hisui_Lago_Gym_EventScript_T2_Intro, Hisui_Lago_Gym_EventScript_T2_Lose
	msgbox Hisui_Lago_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Lago_Gym_EventScript_T2_Intro::
	.string "Eu perdi uma aposta e tenho que\n"
	.string "batalhar com todos!$"

Hisui_Lago_Gym_EventScript_T2_Lose::
	.string "Mais uma para a conta...$"

Hisui_Lago_Gym_EventScript_T2_After::
	.string "Só faltam noventa e sete.$"

Hisui_Lago_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Hisui_Lago_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Hisui_Lago_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_CALABA
	trainerbattle_no_intro TRAINER_HISUI_LEADER_CALABA, Hisui_Lago_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_HISUI_GATE_CORONET1
	message Hisui_Lago_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_KANGASKHANITE
Hisui_Lago_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Lago_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Lago_Gym_EventScript_Leader_Intro::
	.string "CALABA: Hmpf! Barulhento feito trovão.\n"
	.string "Na minha época se pedia licença ao\l"
	.string "brejo.\p"
	.string "O URSALUNA vai ensinar!$"

Hisui_Lago_Gym_EventScript_Leader_Lose::
	.string "CALABA: Hmpf. ...Nada mal.$"

Hisui_Lago_Gym_EventScript_Leader_After::
	.string "CALABA: A PLACA DA TURFA. Suba a\n"
	.string "montanha, e limpe os pés antes.$"

Hisui_Lago_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA TURFA de\n"
	.string "CALABA!$"

