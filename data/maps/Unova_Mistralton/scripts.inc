Unova_Mistralton_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Mistralton_OnTransition
	.byte 0

Unova_Mistralton_OnTransition::
	call Unova_Mistralton_ShowCherenForca
	end

Unova_Mistralton_EventScript_Sign1::
	msgbox Unova_Mistralton_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Mistralton_EventScript_Sign1_Text::
	.string "MISTRALTON\p"
	.string "Pista de pouso: olhe para cima!$"

Unova_Mistralton_EventScript_Sign2::
	msgbox Unova_Mistralton_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Mistralton_EventScript_Sign2_Text::
	.string "GINÁSIO DE MISTRALTON\p"
	.string "LÍDER: SKYLA\p"
	.string "A aviadora dos céus altos!$"

Unova_Mistralton_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Unova_Mistralton_EventScript_GateN_Open
	msgbox Unova_Mistralton_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Unova_Mistralton_EventScript_GateN_Open::
	setflag FLAG_UNOVA_GATE_ROTA7
	goto Regions_EventScript_GateOpens

Unova_Mistralton_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 6 INSÍGNIAs\n"
	.string "desta região.$"

Unova_Mistralton_EventScript_Npc1::
	msgbox Unova_Mistralton_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Mistralton_EventScript_Npc1_Text::
	.string "A SKYLA entrega legumes de avião. São\n"
	.string "os legumes mais rápidos do mundo.$"

Unova_Mistralton_EventScript_Npc2::
	msgbox Unova_Mistralton_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Mistralton_EventScript_Npc2_Text::
	.string "Na torre, o sino toca por quem partiu.\n"
	.string "Toque uma vez por mim.$"

Unova_Mistralton_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SWANNA, CRY_MODE_NORMAL
	msgbox Unova_Mistralton_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Mistralton_EventScript_Pet1_Text::
	.string "Swaaan!$"

Unova_Mistralton_ShowCherenForca::
	goto_if_set FLAG_UNOVA_TALE_CHERENFORCA, Unova_Mistralton_HideCherenForca
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Unova_Mistralton_HideCherenForca
	clearflag FLAG_TEMP_14
	return

Unova_Mistralton_HideCherenForca::
	setflag FLAG_TEMP_14
	return

Unova_Mistralton_EventScript_TaleCherenForca::
	lock
	faceplayer
	msgbox Unova_Mistralton_EventScript_TaleCherenForca_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_CHEREN_FORCA, Unova_Mistralton_EventScript_TaleCherenForca_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_CHEREN_FORCA, Unova_Mistralton_EventScript_TaleCherenForca_F1_Lose
Unova_Mistralton_EventScript_TaleCherenForca_F1::
	giveitem ITEM_MAX_ELIXIR
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Mistralton_EventScript_TaleCherenForca_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_CHERENFORCA
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Mistralton_EventScript_TaleCherenForca_Text::
	.string "CHEREN: O ALDER me perguntou: depois de\n"
	.string "ficar forte, você vai fazer o quê?\p"
	.string "Eu não soube responder. Eu!\p"
	.string "Lute comigo. Talvez a resposta apareça\n"
	.string "no meio.$"

Unova_Mistralton_EventScript_TaleCherenForca_F1_Lose::
	.string "CHEREN: Eu calculei tudo, menos você.$"

Unova_Mistralton_EventScript_TaleCherenForca_After::
	.string "CHEREN: Ficar forte só por ficar... é\n"
	.string "vazio. Eu preciso pensar. Obrigado.$"

