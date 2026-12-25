Sinnoh_Eterna_Gym_MapScripts::
	.byte 0

Sinnoh_Eterna_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ETERNA_GYM_T1, Sinnoh_Eterna_Gym_EventScript_T1_Intro, Sinnoh_Eterna_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Eterna_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Eterna_Gym_EventScript_T1_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Sinnoh_Eterna_Gym_EventScript_T1_Lose::
	.string "E ele ainda nem se pôs...$"

Sinnoh_Eterna_Gym_EventScript_T1_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Sinnoh_Eterna_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ETERNA_GYM_T2, Sinnoh_Eterna_Gym_EventScript_T2_Intro, Sinnoh_Eterna_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Eterna_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Eterna_Gym_EventScript_T2_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Sinnoh_Eterna_Gym_EventScript_T2_Lose::
	.string "Agora eu sei como você as ganhou.$"

Sinnoh_Eterna_Gym_EventScript_T2_After::
	.string "Vou atrás das minhas também.$"

Sinnoh_Eterna_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Sinnoh_Eterna_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Sinnoh_Eterna_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_GARDENIA
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_GARDENIA, Sinnoh_Eterna_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_SINNOH_GATE_ROTA208
	message Sinnoh_Eterna_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ABOMASITE
Sinnoh_Eterna_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Eterna_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Eterna_Gym_EventScript_Leader_Intro::
	.string "GARDENIA: Senti a sua chegada pelo\n"
	.string "cheiro da grama pisada.\p"
	.string "Pisou com respeito. Gostei. Agora, lute!$"

Sinnoh_Eterna_Gym_EventScript_Leader_Lose::
	.string "GARDENIA: Incrível! Você podou o meu\n"
	.string "jardim inteiro.$"

Sinnoh_Eterna_Gym_EventScript_Leader_After::
	.string "GARDENIA: A INSÍGNIA DA FLORESTA\n"
	.string "combina com você. E, por favor, não me\l"
	.string "chame para a mansão.$"

Sinnoh_Eterna_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FLORESTA\n"
	.string "de GARDENIA!$"

