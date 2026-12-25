Galar_Motostoke_Gym_MapScripts::
	.byte 0

Galar_Motostoke_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_MOTOSTOKE_GYM_T1, Galar_Motostoke_Gym_EventScript_T1_Intro, Galar_Motostoke_Gym_EventScript_T1_Lose
	msgbox Galar_Motostoke_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Motostoke_Gym_EventScript_T1_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Galar_Motostoke_Gym_EventScript_T1_Lose::
	.string "No desenho eu ganhava.$"

Galar_Motostoke_Gym_EventScript_T1_After::
	.string "Vou borrar o final.$"

Galar_Motostoke_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_MOTOSTOKE_GYM_T2, Galar_Motostoke_Gym_EventScript_T2_Intro, Galar_Motostoke_Gym_EventScript_T2_Lose
	msgbox Galar_Motostoke_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Motostoke_Gym_EventScript_T2_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Galar_Motostoke_Gym_EventScript_T2_Lose::
	.string "Agora sim, vou dormir.$"

Galar_Motostoke_Gym_EventScript_T2_After::
	.string "Zzz... mais uma... zzz...$"

Galar_Motostoke_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Galar_Motostoke_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Galar_Motostoke_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_KABU
	trainerbattle_no_intro TRAINER_GALAR_LEADER_KABU, Galar_Motostoke_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_GALAR_GATE_SELVAGEM
	message Galar_Motostoke_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_HOUNDOOMINITE
Galar_Motostoke_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Motostoke_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Motostoke_Gym_EventScript_Leader_Intro::
	.string "KABU: Eu vim de HOENN jovem, perdi, perdi\n"
	.string "e aprendi.\p"
	.string "Corpo quente, cabeça fria. É hora de\n"
	.string "FERVER!$"

Galar_Motostoke_Gym_EventScript_Leader_Lose::
	.string "KABU: Grande chama. A sua.$"

Galar_Motostoke_Gym_EventScript_Leader_After::
	.string "KABU: A INSÍGNIA FOGO! Dizem que muitos\n"
	.string "param aqui. Você nem está suando.$"

Galar_Motostoke_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FOGO de\n"
	.string "KABU!$"

