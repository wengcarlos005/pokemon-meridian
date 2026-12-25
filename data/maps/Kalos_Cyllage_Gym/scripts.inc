Kalos_Cyllage_Gym_MapScripts::
	.byte 0

Kalos_Cyllage_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_CYLLAGE_GYM_T1, Kalos_Cyllage_Gym_EventScript_T1_Intro, Kalos_Cyllage_Gym_EventScript_T1_Lose
	msgbox Kalos_Cyllage_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Cyllage_Gym_EventScript_T1_Intro::
	.string "Dizem que uma lenda dorme nesta região.$"

Kalos_Cyllage_Gym_EventScript_T1_Lose::
	.string "Quem dormiu no ponto fui eu.$"

Kalos_Cyllage_Gym_EventScript_T1_After::
	.string "Se ela acordar, eu quero estar perto.$"

Kalos_Cyllage_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_CYLLAGE_GYM_T2, Kalos_Cyllage_Gym_EventScript_T2_Intro, Kalos_Cyllage_Gym_EventScript_T2_Lose
	msgbox Kalos_Cyllage_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Cyllage_Gym_EventScript_T2_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Kalos_Cyllage_Gym_EventScript_T2_Lose::
	.string "A regra não falava em perder.$"

Kalos_Cyllage_Gym_EventScript_T2_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Kalos_Cyllage_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Kalos_Cyllage_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Kalos_Cyllage_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_GRANT
	trainerbattle_no_intro TRAINER_KALOS_LEADER_GRANT, Kalos_Cyllage_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_KALOS_GATE_ROTA11
	message Kalos_Cyllage_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_TYRANITARITE
Kalos_Cyllage_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Cyllage_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Cyllage_Gym_EventScript_Leader_Intro::
	.string "GRANT: Cada parede tem um caminho. O\n"
	.string "seu passa por mim.\p"
	.string "Vamos ver até onde você sobe!$"

Kalos_Cyllage_Gym_EventScript_Leader_Lose::
	.string "GRANT: Você chegou ao topo primeiro.$"

Kalos_Cyllage_Gym_EventScript_Leader_After::
	.string "GRANT: A INSÍGNIA DO PENHASCO é sua. A\n"
	.string "KORRINA, em SHALOUR, vai adorar você.$"

Kalos_Cyllage_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PENHASCO\n"
	.string "de GRANT!$"

