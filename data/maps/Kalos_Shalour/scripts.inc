Kalos_Shalour_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Shalour_OnTransition
	.byte 0

Kalos_Shalour_OnTransition::
	call Kalos_Shalour_ShowTorreMega
	end

Kalos_Shalour_EventScript_Sign1::
	msgbox Kalos_Shalour_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Shalour_EventScript_Sign1_Text::
	.string "SHALOUR\p"
	.string "A maré decide a hora da visita.$"

Kalos_Shalour_EventScript_Sign2::
	msgbox Kalos_Shalour_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Shalour_EventScript_Sign2_Text::
	.string "GINÁSIO DE SHALOUR\p"
	.string "LÍDER: KORRINA\p"
	.string "A herdeira da MEGAEVOLUÇÃO!$"

Kalos_Shalour_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Kalos_Shalour_EventScript_GateE_Open
	msgbox Kalos_Shalour_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Shalour_EventScript_GateE_Open::
	setflag FLAG_KALOS_GATE_ROTA12
	goto Regions_EventScript_GateOpens

Kalos_Shalour_EventScript_GateE_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 3 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Kalos_Shalour_EventScript_Npc1::
	msgbox Kalos_Shalour_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Shalour_EventScript_Npc1_Text::
	.string "Quando a maré sobe, a TORRE DA\n"
	.string "MAESTRIA vira ilha.$"

Kalos_Shalour_EventScript_Npc2::
	msgbox Kalos_Shalour_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Shalour_EventScript_Npc2_Text::
	.string "A KORRINA nunca tira os patins. Nem\n"
	.string "para lutar!$"

Kalos_Shalour_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LUCARIO, CRY_MODE_NORMAL
	msgbox Kalos_Shalour_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Shalour_EventScript_Pet1_Text::
	.string "Grrau! (Um cumprimento de punho.)$"

Kalos_Shalour_ShowTorreMega::
	goto_if_set FLAG_KALOS_TALE_TORREMEGA, Kalos_Shalour_HideTorreMega
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Kalos_Shalour_HideTorreMega
	clearflag FLAG_TEMP_14
	return

Kalos_Shalour_HideTorreMega::
	setflag FLAG_TEMP_14
	return

Kalos_Shalour_EventScript_TaleTorreMega::
	lock
	faceplayer
	msgbox Kalos_Shalour_EventScript_TaleTorreMega_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_TORRE_MEGA, Kalos_Shalour_EventScript_TaleTorreMega_F1
	trainerbattle_no_intro TRAINER_KALOS_TALE_TORRE_MEGA, Kalos_Shalour_EventScript_TaleTorreMega_F1_Lose
Kalos_Shalour_EventScript_TaleTorreMega_F1::
	givemon SPECIES_LUCARIO, 527
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Shalour_EventScript_TaleTorreMega_Got0
	waitmessage
	waitfanfare
	msgbox Kalos_Shalour_EventScript_TaleTorreMega_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_TORREMEGA
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Shalour_EventScript_TaleTorreMega_Text::
	.string "KORRINA: Você sabe por que esta é a\n"
	.string "TORRE DA MAESTRIA? Aqui nasceu a\l"
	.string "MEGAEVOLUÇÃO!\p"
	.string "O meu LUCARIO não para de olhar para\n"
	.string "você. Ele escolheu.\p"
	.string "Uma luta no topo, MEGA contra MEGA. Se o\n"
	.string "laço for de verdade, ele vai com você!$"

Kalos_Shalour_EventScript_TaleTorreMega_F1_Lose::
	.string "KORRINA: A aura de vocês dois é uma só!$"

Kalos_Shalour_EventScript_TaleTorreMega_After::
	.string "KORRINA: Ele sorriu. Ele NUNCA sorri!\n"
	.string "Cuida bem dele. E a luta no ringue\l"
	.string "continua valendo, viu?$"

Kalos_Shalour_EventScript_TaleTorreMega_Got0::
	.string "{PLAYER} recebeu LUCARIO!$"

