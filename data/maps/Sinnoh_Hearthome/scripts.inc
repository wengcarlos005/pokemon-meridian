Sinnoh_Hearthome_MapScripts::
	.byte 0

Sinnoh_Hearthome_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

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
	msgbox Sinnoh_Hearthome_EventScript_GateE_Text, MSGBOX_NPC
	end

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

