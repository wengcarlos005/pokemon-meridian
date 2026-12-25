Paldea_Medali_Gym_MapScripts::
	.byte 0

Paldea_Medali_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_MEDALI_GYM_T1, Paldea_Medali_Gym_EventScript_T1_Intro, Paldea_Medali_Gym_EventScript_T1_Lose
	msgbox Paldea_Medali_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Medali_Gym_EventScript_T1_Intro::
	.string "Já fui mais jovem, mas nunca fui mais\n"
	.string "forte!$"

Paldea_Medali_Gym_EventScript_T1_Lose::
	.string "Fui mais forte, sim. Ontem.$"

Paldea_Medali_Gym_EventScript_T1_After::
	.string "A estrada ensina quem anda nela.$"

Paldea_Medali_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_MEDALI_GYM_T2, Paldea_Medali_Gym_EventScript_T2_Intro, Paldea_Medali_Gym_EventScript_T2_Lose
	msgbox Paldea_Medali_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Medali_Gym_EventScript_T2_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Paldea_Medali_Gym_EventScript_T2_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Paldea_Medali_Gym_EventScript_T2_After::
	.string "Página doze: você, sorrindo.$"

Paldea_Medali_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Paldea_Medali_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	goto_if_unset FLAG_PALDEA_VILLAIN_GONE, Paldea_Medali_Gym_EventScript_Leader_Busy
	msgbox Paldea_Medali_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_LARRY
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_LARRY, Paldea_Medali_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	setflag FLAG_PALDEA_GATE_GLASEADO
	message Paldea_Medali_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_KANGASKHANITE
Paldea_Medali_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Medali_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Medali_Gym_EventScript_Leader_Busy::
	msgbox Paldea_Medali_Gym_EventScript_Leader_BusyText, MSGBOX_DEFAULT
	release
	end

Paldea_Medali_Gym_EventScript_Leader_BusyText::
	.string "LARRY: Lamento. A EQUIPE STAR ocupou o\n"
	.string "porto MARINADA. O meu chefe pediu para\l"
	.string "esperar. Eu espero bem.$"

Paldea_Medali_Gym_EventScript_Leader_Intro::
	.string "LARRY: Boa tarde. Eu sou o LARRY. Vou\n"
	.string "ser breve, tenho outro turno.\p"
	.string "O comum tem a sua força. Por favor,\n"
	.string "comece.$"

Paldea_Medali_Gym_EventScript_Leader_Lose::
	.string "LARRY: Hum. Vou anotar como imprevisto.$"

Paldea_Medali_Gym_EventScript_Leader_After::
	.string "LARRY: Aqui está a INSÍGNIA NORMAL.\n"
	.string "Recibo? ...Não tem recibo.$"

Paldea_Medali_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA NORMAL de\n"
	.string "LARRY!$"

