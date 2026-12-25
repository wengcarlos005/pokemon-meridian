Hisui_Celestica_Gym_MapScripts::
	.byte 0

Hisui_Celestica_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CELESTICA_GYM_T1, Hisui_Celestica_Gym_EventScript_T1_Intro, Hisui_Celestica_Gym_EventScript_T1_Lose
	msgbox Hisui_Celestica_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Celestica_Gym_EventScript_T1_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Hisui_Celestica_Gym_EventScript_T1_Lose::
	.string "E ele ainda nem se pôs...$"

Hisui_Celestica_Gym_EventScript_T1_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Hisui_Celestica_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CELESTICA_GYM_T2, Hisui_Celestica_Gym_EventScript_T2_Intro, Hisui_Celestica_Gym_EventScript_T2_Lose
	msgbox Hisui_Celestica_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Celestica_Gym_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Hisui_Celestica_Gym_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Hisui_Celestica_Gym_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Hisui_Celestica_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Hisui_Celestica_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Hisui_Celestica_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_MELLI
	trainerbattle_no_intro TRAINER_HISUI_LEADER_MELLI, Hisui_Celestica_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	message Hisui_Celestica_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MANECTITE
Hisui_Celestica_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Celestica_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Celestica_Gym_EventScript_Leader_Intro::
	.string "MELLI: Você está diante do grande, do\n"
	.string "belo, do modesto MELLI!\p"
	.string "O nobre ELECTRODE está ótimo!\n"
	.string "Explosivo! Não precisa de VOCÊ!$"

Hisui_Celestica_Gym_EventScript_Leader_Lose::
	.string "MELLI: Isto... foi culpa do sol nos\n"
	.string "olhos!$"

Hisui_Celestica_Gym_EventScript_Leader_After::
	.string "MELLI: Está bem, tome a PLACA DA\n"
	.string "FAÍSCA! O comandante KAMADO se\l"
	.string "trancou nas ruínas. Isso até EU acho\l"
	.string "exagero.$"

Hisui_Celestica_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FAÍSCA de\n"
	.string "MELLI!$"

