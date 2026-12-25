Unova_Nacrene_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nacrene_OnTransition
	.byte 0

Unova_Nacrene_OnTransition::
	call Unova_Nacrene_ShowPedraClara
	end

Unova_Nacrene_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign1::
	msgbox Unova_Nacrene_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign1_Text::
	.string "NACRENE\p"
	.string "Armazéns velhos, ideias novas.$"

Unova_Nacrene_EventScript_Sign2::
	msgbox Unova_Nacrene_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign2_Text::
	.string "MUSEU E GINÁSIO\p"
	.string "LÍDER: LENORA\p"
	.string "Arqueóloga com muita experiência!$"

Unova_Nacrene_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Unova_Nacrene_EventScript_GateW_Open
	msgbox Unova_Nacrene_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Unova_Nacrene_EventScript_GateW_Open::
	setflag FLAG_UNOVA_GATE_PONTEFLECHA
	goto Regions_EventScript_GateOpens

Unova_Nacrene_EventScript_GateW_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 2 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Unova_Nacrene_EventScript_Npc1::
	msgbox Unova_Nacrene_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Nacrene_EventScript_Npc1_Text::
	.string "Eu pinto só POKéMON que não existem.\n"
	.string "Ainda.$"

Unova_Nacrene_EventScript_Npc2::
	msgbox Unova_Nacrene_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Nacrene_EventScript_Npc2_Text::
	.string "O museu tem uma pedra branca que\n"
	.string "ninguém quer. Ela é quentinha.$"

Unova_Nacrene_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WATCHOG, CRY_MODE_NORMAL
	msgbox Unova_Nacrene_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Nacrene_EventScript_Pet1_Text::
	.string "Watch! (Fica de olho.)$"

Unova_Nacrene_ShowPedraClara::
	goto_if_set FLAG_UNOVA_TALE_PEDRACLARA, Unova_Nacrene_HidePedraClara
	goto_if_unset FLAG_UNOVA_TALE_CASTELOAREIA, Unova_Nacrene_HidePedraClara
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Unova_Nacrene_HidePedraClara
	clearflag FLAG_TEMP_14
	return

Unova_Nacrene_HidePedraClara::
	setflag FLAG_TEMP_14
	return

Unova_Nacrene_EventScript_TalePedraClara::
	lock
	faceplayer
	msgbox Unova_Nacrene_EventScript_TalePedraClara_Text, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Nacrene_EventScript_TalePedraClara_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_PEDRACLARA
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Nacrene_EventScript_TalePedraClara_Text::
	.string "LENORA: Esta pedra branca do museu\n"
	.string "está esquentando desde que o dragão\l"
	.string "negro acordou.\p"
	.string "É a PEDRA CLARA! O RESHIRAM dorme aqui\n"
	.string "dentro. Ele só acorda para quem busca a\l"
	.string "VERDADE.\p"
	.string "Leve com você até a LIGA. Quando\n"
	.string "chegar a hora, ela vai saber.$"

Unova_Nacrene_EventScript_TalePedraClara_After::
	.string "LENORA: E volte para me contar! Eu\n"
	.string "quero escrever a plaquinha.$"

Unova_Nacrene_EventScript_TaleFossilPena::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_TALE_FOSSILPENA, Unova_Nacrene_EventScript_TaleFossilPena_Done
	msgbox Unova_Nacrene_EventScript_TaleFossilPena_Text, MSGBOX_DEFAULT
	checkitem ITEM_PLUME_FOSSIL, 1
	goto_if_eq VAR_RESULT, FALSE, Unova_Nacrene_EventScript_TaleFossilPena_Later
	msgbox Unova_Nacrene_EventScript_TaleFossilPena_Mid, MSGBOX_DEFAULT
	givemon SPECIES_ARCHEN, 414
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Unova_Nacrene_EventScript_TaleFossilPena_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_PLUME_FOSSIL, 1
	setflag FLAG_UNOVA_TALE_FOSSILPENA
Unova_Nacrene_EventScript_TaleFossilPena_Done::
	msgbox Unova_Nacrene_EventScript_TaleFossilPena_After, MSGBOX_DEFAULT
	release
	end

Unova_Nacrene_EventScript_TaleFossilPena_Later::
	msgbox Unova_Nacrene_EventScript_TaleFossilPena_LaterText, MSGBOX_DEFAULT
	release
	end

Unova_Nacrene_EventScript_TaleFossilPena_Text::
	.string "O MUSEU devolve a vida aos fósseis!\n"
	.string "Você tem um FÓSSIL PENA?$"

Unova_Nacrene_EventScript_TaleFossilPena_Mid::
	.string "Um pássaro que ainda não sabe que é\n"
	.string "pássaro! Um momento... BZZZT!$"

Unova_Nacrene_EventScript_TaleFossilPena_LaterText::
	.string "Um FÓSSIL PENA anda por esta cidade\n"
	.string "mesmo. Procure nas casas.$"

Unova_Nacrene_EventScript_TaleFossilPena_After::
	.string "Ele corre melhor do que voa. Não conte\n"
	.string "para ele.$"

Unova_Nacrene_EventScript_TaleFossilPena_Got0::
	.string "{PLAYER} recebeu ARCHEN!$"

