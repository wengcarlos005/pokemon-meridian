Unova_Mistralton_Gym_MapScripts::
	.byte 0

Unova_Mistralton_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_MISTRALTON_GYM_T1, Unova_Mistralton_Gym_EventScript_T1_Intro, Unova_Mistralton_Gym_EventScript_T1_Lose
	msgbox Unova_Mistralton_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Mistralton_Gym_EventScript_T1_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Unova_Mistralton_Gym_EventScript_T1_Lose::
	.string "É bonito e bate forte!$"

Unova_Mistralton_Gym_EventScript_T1_After::
	.string "Posso só fazer um carinho nele?$"

Unova_Mistralton_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_MISTRALTON_GYM_T2, Unova_Mistralton_Gym_EventScript_T2_Intro, Unova_Mistralton_Gym_EventScript_T2_Lose
	msgbox Unova_Mistralton_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Mistralton_Gym_EventScript_T2_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Unova_Mistralton_Gym_EventScript_T2_Lose::
	.string "E ele ainda nem se pôs...$"

Unova_Mistralton_Gym_EventScript_T2_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Unova_Mistralton_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Unova_Mistralton_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Unova_Mistralton_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_SKYLA
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_SKYLA, Unova_Mistralton_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_UNOVA_GATE_ROTA7
	message Unova_Mistralton_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_PIDGEOTITE
Unova_Mistralton_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Mistralton_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Mistralton_Gym_EventScript_Leader_Intro::
	.string "SKYLA: Finalmente! Eu estava aquecendo\n"
	.string "as turbinas.\p"
	.string "Aperte o cinto, vamos decolar!$"

Unova_Mistralton_Gym_EventScript_Leader_Lose::
	.string "SKYLA: Mayday! Mayday! Que voo!$"

Unova_Mistralton_Gym_EventScript_Leader_After::
	.string "SKYLA: Pouso perfeito! A INSÍGNIA DO\n"
	.string "JATO é sua. Leve um casaco para o MONTE\l"
	.string "TWIST.$"

Unova_Mistralton_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA JATO de\n"
	.string "SKYLA!$"

