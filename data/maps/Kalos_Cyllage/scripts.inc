Kalos_Cyllage_MapScripts::
	.byte 0

Kalos_Cyllage_EventScript_Sign1::
	msgbox Kalos_Cyllage_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Cyllage_EventScript_Sign1_Text::
	.string "CYLLAGE\p"
	.string "Onde a rocha encontra o mar.$"

Kalos_Cyllage_EventScript_Sign2::
	msgbox Kalos_Cyllage_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Cyllage_EventScript_Sign2_Text::
	.string "GINÁSIO DE CYLLAGE\p"
	.string "LÍDER: GRANT\p"
	.string "O escalador incansável!$"

Kalos_Cyllage_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Kalos_Cyllage_EventScript_GateN_Open
	msgbox Kalos_Cyllage_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Cyllage_EventScript_GateN_Open::
	setflag FLAG_KALOS_GATE_ROTA11
	goto Regions_EventScript_GateOpens

Kalos_Cyllage_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 2 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Kalos_Cyllage_EventScript_Npc1::
	msgbox Kalos_Cyllage_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Cyllage_EventScript_Npc1_Text::
	.string "O GRANT sobe este paredão antes do\n"
	.string "café da manhã. Sem corda!$"

Kalos_Cyllage_EventScript_Npc2::
	msgbox Kalos_Cyllage_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Cyllage_EventScript_Npc2_Text::
	.string "A volta ciclística termina aqui. A minha\n"
	.string "terminou no poste.$"

Kalos_Cyllage_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BINACLE, CRY_MODE_NORMAL
	msgbox Kalos_Cyllage_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Cyllage_EventScript_Pet1_Text::
	.string "Bi! Na-cle! (Um discorda do outro.)$"

Kalos_Cyllage_EventScript_TaleFossilMand::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_TALE_FOSSILMAND, Kalos_Cyllage_EventScript_TaleFossilMand_Done
	msgbox Kalos_Cyllage_EventScript_TaleFossilMand_Text, MSGBOX_DEFAULT
	checkitem ITEM_JAW_FOSSIL, 1
	goto_if_eq VAR_RESULT, FALSE, Kalos_Cyllage_EventScript_TaleFossilMand_Later
	msgbox Kalos_Cyllage_EventScript_TaleFossilMand_Mid, MSGBOX_DEFAULT
	givemon SPECIES_TYRUNT, 514
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Cyllage_EventScript_TaleFossilMand_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_JAW_FOSSIL, 1
	setflag FLAG_KALOS_TALE_FOSSILMAND
Kalos_Cyllage_EventScript_TaleFossilMand_Done::
	msgbox Kalos_Cyllage_EventScript_TaleFossilMand_After, MSGBOX_DEFAULT
	release
	end

Kalos_Cyllage_EventScript_TaleFossilMand_Later::
	msgbox Kalos_Cyllage_EventScript_TaleFossilMand_LaterText, MSGBOX_DEFAULT
	release
	end

Kalos_Cyllage_EventScript_TaleFossilMand_Text::
	.string "O laboratório de AMBRETTE me emprestou\n"
	.string "a máquina deles! Você tem um FÓSSIL\l"
	.string "MANDÍBULA?$"

Kalos_Cyllage_EventScript_TaleFossilMand_Mid::
	.string "Um tirano em miniatura! Lá vai... BZZZT!$"

Kalos_Cyllage_EventScript_TaleFossilMand_LaterText::
	.string "Alguém desta cidade tem um. Pergunte\n"
	.string "nas casas.$"

Kalos_Cyllage_EventScript_TaleFossilMand_After::
	.string "Ele morde tudo. Tudo mesmo. Conte os\n"
	.string "seus dedos.$"

Kalos_Cyllage_EventScript_TaleFossilMand_Got0::
	.string "{PLAYER} recebeu TYRUNT!$"

