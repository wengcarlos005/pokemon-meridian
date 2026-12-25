Unova_Driftveil_Gym_MapScripts::
	.byte 0

Unova_Driftveil_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_DRIFTVEIL_GYM_T1, Unova_Driftveil_Gym_EventScript_T1_Intro, Unova_Driftveil_Gym_EventScript_T1_Lose
	msgbox Unova_Driftveil_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Driftveil_Gym_EventScript_T1_Intro::
	.string "Vou te mostrar como se faz nesta\n"
	.string "região!$"

Unova_Driftveil_Gym_EventScript_T1_Lose::
	.string "Aqui a gente também perde, às vezes.$"

Unova_Driftveil_Gym_EventScript_T1_After::
	.string "Volte sempre. Mas avise antes.$"

Unova_Driftveil_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_DRIFTVEIL_GYM_T2, Unova_Driftveil_Gym_EventScript_T2_Intro, Unova_Driftveil_Gym_EventScript_T2_Lose
	msgbox Unova_Driftveil_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Driftveil_Gym_EventScript_T2_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Unova_Driftveil_Gym_EventScript_T2_Lose::
	.string "Mais uma para a sua lista.$"

Unova_Driftveil_Gym_EventScript_T2_After::
	.string "Continue. Eu torço por você.$"

Unova_Driftveil_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Unova_Driftveil_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Unova_Driftveil_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_CLAY
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_CLAY, Unova_Driftveil_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	setflag FLAG_UNOVA_GATE_ROTA6
	message Unova_Driftveil_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GARCHOMPITE
Unova_Driftveil_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Driftveil_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Driftveil_Gym_EventScript_Leader_Intro::
	.string "CLAY: Você tem coragem, forasteiro.\n"
	.string "Coragem não paga conta.\p"
	.string "Cave fundo ou volte para casa!$"

Unova_Driftveil_Gym_EventScript_Leader_Lose::
	.string "CLAY: Hã! Me enterrou na minha mina.$"

Unova_Driftveil_Gym_EventScript_Leader_After::
	.string "CLAY: Trato é trato. INSÍGNIA DO\n"
	.string "TREMOR. A gruta do norte está livre.\l"
	.string "Agora chispa!$"

Unova_Driftveil_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA TREMOR de\n"
	.string "CLAY!$"

