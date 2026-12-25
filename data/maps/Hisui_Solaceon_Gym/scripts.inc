Hisui_Solaceon_Gym_MapScripts::
	.byte 0

Hisui_Solaceon_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_SOLACEON_GYM_T1, Hisui_Solaceon_Gym_EventScript_T1_Intro, Hisui_Solaceon_Gym_EventScript_T1_Lose
	msgbox Hisui_Solaceon_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Solaceon_Gym_EventScript_T1_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Hisui_Solaceon_Gym_EventScript_T1_Lose::
	.string "Agora sim, vou dormir.$"

Hisui_Solaceon_Gym_EventScript_T1_After::
	.string "Zzz... mais uma... zzz...$"

Hisui_Solaceon_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_SOLACEON_GYM_T2, Hisui_Solaceon_Gym_EventScript_T2_Intro, Hisui_Solaceon_Gym_EventScript_T2_Lose
	msgbox Hisui_Solaceon_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Solaceon_Gym_EventScript_T2_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Hisui_Solaceon_Gym_EventScript_T2_Lose::
	.string "No desenho eu ganhava.$"

Hisui_Solaceon_Gym_EventScript_T2_After::
	.string "Vou borrar o final.$"

Hisui_Solaceon_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Hisui_Solaceon_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Hisui_Solaceon_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_AREZU
	trainerbattle_no_intro TRAINER_HISUI_LEADER_AREZU, Hisui_Solaceon_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_HISUI_GATE_CHARCO2
	message Hisui_Solaceon_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_LOPUNNITE
Hisui_Solaceon_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Solaceon_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Solaceon_Gym_EventScript_Leader_Intro::
	.string "AREZU: Ai, esse seu cabelo! Mas primeiro\n"
	.string "a LILLIGANT. Ela dança sem parar desde\l"
	.string "o raio.\p"
	.string "Dance com ela, por favor!$"

Hisui_Solaceon_Gym_EventScript_Leader_Lose::
	.string "AREZU: Que passo final!$"

Hisui_Solaceon_Gym_EventScript_Leader_After::
	.string "AREZU: A PLACA DA FLOR! E um corte\n"
	.string "grátis. A CALABA é brava, então chegue\l"
	.string "penteado.$"

Hisui_Solaceon_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FLOR de\n"
	.string "AREZU!$"

