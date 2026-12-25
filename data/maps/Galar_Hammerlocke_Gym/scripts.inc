Galar_Hammerlocke_Gym_MapScripts::
	.byte 0

Galar_Hammerlocke_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_HAMMERLOCKE_GYM_T1, Galar_Hammerlocke_Gym_EventScript_T1_Intro, Galar_Hammerlocke_Gym_EventScript_T1_Lose
	msgbox Galar_Hammerlocke_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Hammerlocke_Gym_EventScript_T1_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Galar_Hammerlocke_Gym_EventScript_T1_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Galar_Hammerlocke_Gym_EventScript_T1_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Galar_Hammerlocke_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_HAMMERLOCKE_GYM_T2, Galar_Hammerlocke_Gym_EventScript_T2_Intro, Galar_Hammerlocke_Gym_EventScript_T2_Lose
	msgbox Galar_Hammerlocke_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Hammerlocke_Gym_EventScript_T2_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Galar_Hammerlocke_Gym_EventScript_T2_Lose::
	.string "Que palavras duras!$"

Galar_Hammerlocke_Gym_EventScript_T2_After::
	.string "Obrigado pela força. Literalmente.$"

Galar_Hammerlocke_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Galar_Hammerlocke_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	goto_if_unset FLAG_GALAR_VILLAIN_GONE, Galar_Hammerlocke_Gym_EventScript_Leader_Busy
	msgbox Galar_Hammerlocke_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_RAIHAN
	trainerbattle_no_intro TRAINER_GALAR_LEADER_RAIHAN, Galar_Hammerlocke_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_GALAR_GATE_ROTA10
	message Galar_Hammerlocke_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SALAMENCITE
Galar_Hammerlocke_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Hammerlocke_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_Gym_EventScript_Leader_Busy::
	msgbox Galar_Hammerlocke_Gym_EventScript_Leader_BusyText, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_Gym_EventScript_Leader_BusyText::
	.string "RAIHAN: Agora não! A MACRO COSMOS\n"
	.string "cortou a energia do estádio. Resolva\l"
	.string "isso em SPIKEMUTH.$"

Galar_Hammerlocke_Gym_EventScript_Leader_Intro::
	.string "RAIHAN: Rarr! O maior rival do LEON, em\n"
	.string "carne, osso e filtro!\p"
	.string "A tempestade luta comigo. Sorria, isto\n"
	.string "vai para as redes!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Galar_Hammerlocke_Gym_EventScript_Leader_Lose::
	.string "RAIHAN: Apaga! APAGA ESSA FOTO!$"

Galar_Hammerlocke_Gym_EventScript_Leader_After::
	.string "RAIHAN: A INSÍGNIA DRAGÃO... São oito.\n"
	.string "Vá para WYNDON e vença o LEON por mim.\l"
	.string "Depois eu venço você.$"

Galar_Hammerlocke_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA DRAGÃO de\n"
	.string "RAIHAN!$"

