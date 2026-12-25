Sinnoh_Canalave_Gym_MapScripts::
	.byte 0

Sinnoh_Canalave_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_CANALAVE_GYM_T1, Sinnoh_Canalave_Gym_EventScript_T1_Intro, Sinnoh_Canalave_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Canalave_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Canalave_Gym_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Sinnoh_Canalave_Gym_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Sinnoh_Canalave_Gym_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Sinnoh_Canalave_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_CANALAVE_GYM_T2, Sinnoh_Canalave_Gym_EventScript_T2_Intro, Sinnoh_Canalave_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Canalave_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Canalave_Gym_EventScript_T2_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Sinnoh_Canalave_Gym_EventScript_T2_Lose::
	.string "É bonito e bate forte!$"

Sinnoh_Canalave_Gym_EventScript_T2_After::
	.string "Posso só fazer um carinho nele?$"

Sinnoh_Canalave_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Sinnoh_Canalave_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Sinnoh_Canalave_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_BYRON
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_BYRON, Sinnoh_Canalave_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_SINNOH_GATE_ROTA216
	message Sinnoh_Canalave_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_STEELIXITE
Sinnoh_Canalave_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Canalave_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Canalave_Gym_EventScript_Leader_Intro::
	.string "BYRON: Você venceu o meu filho ROARK.\n"
	.string "Então vai provar a parede de verdade!\p"
	.string "BYRON, das defesas de aço, aceita!$"

Sinnoh_Canalave_Gym_EventScript_Leader_Lose::
	.string "BYRON: Hah! O meu aço dobrou, mas não\n"
	.string "quebrou!$"

Sinnoh_Canalave_Gym_EventScript_Leader_After::
	.string "BYRON: A INSÍGNIA DA MINA! Agora o\n"
	.string "norte está aberto para você. Leve\l"
	.string "casaco.$"

Sinnoh_Canalave_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA MINA de\n"
	.string "BYRON!$"

