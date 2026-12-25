Sinnoh_Hearthome_MapScripts::
	.byte 0

Sinnoh_Hearthome_EventScript_Sign1::
	msgbox Sinnoh_Hearthome_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Hearthome_EventScript_Sign1_Text::
	.string "HEARTHOME\p"
	.string "Onde os corações se encontram.$"

Sinnoh_Hearthome_EventScript_Sign2::
	msgbox Sinnoh_Hearthome_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Hearthome_EventScript_Sign2_Text::
	.string "GINÁSIO DE HEARTHOME\p"
	.string "LÍDER: FANTINA\p"
	.string "A dançarina que flutua!$"

Sinnoh_Hearthome_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Sinnoh_Hearthome_EventScript_GateE_Open
	msgbox Sinnoh_Hearthome_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_EventScript_GateE_Open::
	setflag FLAG_SINNOH_GATE_ROTA209
	goto Regions_EventScript_GateOpens

Sinnoh_Hearthome_EventScript_GateE_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 3 INSÍGNIAs.$"

Sinnoh_Hearthome_EventScript_Npc1::
	msgbox Sinnoh_Hearthome_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Hearthome_EventScript_Npc1_Text::
	.string "O meu POKéMON ganhou o concurso de\n"
	.string "charme. Puxou a mim!$"

Sinnoh_Hearthome_EventScript_Npc2::
	msgbox Sinnoh_Hearthome_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Hearthome_EventScript_Npc2_Text::
	.string "Três estradas saem daqui. Todas valem a\n"
	.string "pena.$"

Sinnoh_Hearthome_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox Sinnoh_Hearthome_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Hearthome_EventScript_Pet1_Text::
	.string "Buneary! (Pula três vezes.)$"

Sinnoh_Hearthome_EventScript_TaleMel::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_TALE_MEL, Sinnoh_Hearthome_EventScript_TaleMel_Done
	msgbox Sinnoh_Hearthome_EventScript_TaleMel_Text, MSGBOX_DEFAULT
	checkitem ITEM_HONEY, 3
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_Hearthome_EventScript_TaleMel_Later
	msgbox Sinnoh_Hearthome_EventScript_TaleMel_Mid, MSGBOX_DEFAULT
	givemon SPECIES_SNORLAX, 320, ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Hearthome_EventScript_TaleMel_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_HONEY, 3
	setflag FLAG_SINNOH_TALE_MEL
Sinnoh_Hearthome_EventScript_TaleMel_Done::
	msgbox Sinnoh_Hearthome_EventScript_TaleMel_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_EventScript_TaleMel_Later::
	msgbox Sinnoh_Hearthome_EventScript_TaleMel_LaterText, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_EventScript_TaleMel_Text::
	.string "Eu quero atrair um POKéMON bem comilão,\n"
	.string "mas o meu MEL acabou!\p"
	.string "Você me traz três potes de MEL?$"

Sinnoh_Hearthome_EventScript_TaleMel_Mid::
	.string "Obrigada! Olha, já apareceu um! E outro!\n"
	.string "Fica com o maior!$"

Sinnoh_Hearthome_EventScript_TaleMel_LaterText::
	.string "O MEL aparece no VALE EÓLICO e nos\n"
	.string "bosques. Eu espero aqui!$"

Sinnoh_Hearthome_EventScript_TaleMel_After::
	.string "Ele comeu o MEL, o pote e a tampa.$"

Sinnoh_Hearthome_EventScript_TaleMel_Got0::
	.string "{PLAYER} recebeu SNORLAX!$"

