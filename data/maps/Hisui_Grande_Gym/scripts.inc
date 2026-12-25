Hisui_Grande_Gym_MapScripts::
	.byte 0

Hisui_Grande_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_GRANDE_GYM_T1, Hisui_Grande_Gym_EventScript_T1_Intro, Hisui_Grande_Gym_EventScript_T1_Lose
	msgbox Hisui_Grande_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Grande_Gym_EventScript_T1_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Hisui_Grande_Gym_EventScript_T1_Lose::
	.string "O caminho é todo seu.$"

Hisui_Grande_Gym_EventScript_T1_After::
	.string "Boa viagem. De verdade.$"

Hisui_Grande_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_GRANDE_GYM_T2, Hisui_Grande_Gym_EventScript_T2_Intro, Hisui_Grande_Gym_EventScript_T2_Lose
	msgbox Hisui_Grande_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Grande_Gym_EventScript_T2_Intro::
	.string "Dizem que uma lenda dorme nesta região.$"

Hisui_Grande_Gym_EventScript_T2_Lose::
	.string "Quem dormiu no ponto fui eu.$"

Hisui_Grande_Gym_EventScript_T2_After::
	.string "Se ela acordar, eu quero estar perto.$"

Hisui_Grande_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Hisui_Grande_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Hisui_Grande_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_LIAN
	trainerbattle_no_intro TRAINER_HISUI_LEADER_LIAN, Hisui_Grande_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_HISUI_GATE_CHARCO1
	message Hisui_Grande_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCIZORITE
Hisui_Grande_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Grande_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Grande_Gym_EventScript_Leader_Intro::
	.string "LIAN: E-eu sou o guardião LIAN! Do CLÃ\n"
	.string "PÉROLA! O KLEAVOR não é mau!\p"
	.string "Foi aquele raio. Me ajuda a acalmar ele!$"

Hisui_Grande_Gym_EventScript_Leader_Lose::
	.string "LIAN: Ele parou... Ele me olhou!$"

Hisui_Grande_Gym_EventScript_Leader_After::
	.string "LIAN: Você é incrível! A PLACA DO\n"
	.string "MACHADO é sua. Eu não chorei, tá?$"

Hisui_Grande_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA MACHADO de\n"
	.string "LIAN!$"

