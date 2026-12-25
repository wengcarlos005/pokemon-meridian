Hisui_Coracao_Gym_MapScripts::
	.byte 0

Hisui_Coracao_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CORACAO_GYM_T1, Hisui_Coracao_Gym_EventScript_T1_Intro, Hisui_Coracao_Gym_EventScript_T1_Lose
	msgbox Hisui_Coracao_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coracao_Gym_EventScript_T1_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Hisui_Coracao_Gym_EventScript_T1_Lose::
	.string "Hoje nada dá certo.$"

Hisui_Coracao_Gym_EventScript_T1_After::
	.string "Pelo menos a paisagem é linda.$"

Hisui_Coracao_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CORACAO_GYM_T2, Hisui_Coracao_Gym_EventScript_T2_Intro, Hisui_Coracao_Gym_EventScript_T2_Lose
	msgbox Hisui_Coracao_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coracao_Gym_EventScript_T2_Intro::
	.string "Esta trilha só tem gente forte.$"

Hisui_Coracao_Gym_EventScript_T2_Lose::
	.string "E você é uma delas.$"

Hisui_Coracao_Gym_EventScript_T2_After::
	.string "Depois daqui fica ainda mais difícil.$"

Hisui_Coracao_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Hisui_Coracao_Gym_EventScript_Leader_Beaten
	msgbox Hisui_Coracao_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_MAI
	trainerbattle_no_intro TRAINER_HISUI_LEADER_MAI, Hisui_Coracao_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_HISUI_GATE_CAMPOS2
	message Hisui_Coracao_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_AUDINITE
Hisui_Coracao_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Coracao_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Coracao_Gym_EventScript_Leader_Intro::
	.string "MAI: Eu sou a MAI, do CLÃ DIAMANTE. O\n"
	.string "nobre WYRDEER só leva quem tem o passo\l"
	.string "leve.\p"
	.string "Prove que não veio machucar ninguém.$"

Hisui_Coracao_Gym_EventScript_Leader_Lose::
	.string "MAI: Ele abaixou a cabeça para você...$"

Hisui_Coracao_Gym_EventScript_Leader_After::
	.string "MAI: Leve a PLACA DO CASCO. O LIAN, na\n"
	.string "ÁRVORE GRANDE, está com medo do\l"
	.string "próprio machado.$"

Hisui_Coracao_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA CASCO de\n"
	.string "MAI!$"

