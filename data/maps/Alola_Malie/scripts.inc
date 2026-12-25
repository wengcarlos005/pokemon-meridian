Alola_Malie_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Malie_OnTransition
	.byte 0

Alola_Malie_OnTransition::
	call Alola_Malie_ShowAether
	call Alola_Malie_ShowPorcas
	end

Alola_Malie_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign1::
	msgbox Alola_Malie_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign1_Text::
	.string "MALIE\p"
	.string "Jardins de JOHTO no meio do mar.$"

Alola_Malie_EventScript_Sign2::
	msgbox Alola_Malie_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Malie_EventScript_Sign2_Text::
	.string "PROVA DO OBSERVATÓRIO\p"
	.string "CAPITÃO: SOPHOCLES\p"
	.string "Gênio com medo do escuro!$"

Alola_Malie_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 5, Alola_Malie_EventScript_GateS_Open
	msgbox Alola_Malie_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Alola_Malie_EventScript_GateS_Open::
	setflag FLAG_ALOLA_GATE_ROTA12
	goto Regions_EventScript_GateOpens

Alola_Malie_EventScript_GateS_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 5 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Alola_Malie_EventScript_GateN::
	msgbox Alola_Malie_EventScript_GateN_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_GateN_Text::
	.string "O barco para PONI não sai: um buraco de\n"
	.string "luz se abriu no céu, em cima da ilha da\l"
	.string "AETHER!$"

Alola_Malie_EventScript_Npc1::
	msgbox Alola_Malie_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_Npc1_Text::
	.string "Os meus avós vieram de JOHTO e fizeram\n"
	.string "este jardim de saudade.$"

Alola_Malie_EventScript_Npc2::
	msgbox Alola_Malie_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Malie_EventScript_Npc2_Text::
	.string "A biblioteca tem um livro que fala de\n"
	.string "uma criança das estrelas.$"

Alola_Malie_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TOGEDEMARU, CRY_MODE_NORMAL
	msgbox Alola_Malie_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Malie_EventScript_Pet1_Text::
	.string "Marumaru! (Espeta quando ri.)$"

Alola_Malie_ShowAether::
	goto_if_unset FLAG_ALOLA_VILLAIN_GONE, Alola_Malie_HideAether
	goto_if_unset FLAG_ALOLA_TALE_NANU, Alola_Malie_HideAether
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Alola_Malie_HideAether
	clearflag FLAG_TEMP_14
	return

Alola_Malie_HideAether::
	setflag FLAG_TEMP_14
	return

Alola_Malie_EventScript_TaleAether::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_TALE_AETHER, Alola_Malie_EventScript_TaleAether_Done
	msgbox Alola_Malie_EventScript_TaleAether_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Alola_Malie_EventScript_TaleAether_Go
Alola_Malie_EventScript_TaleAether_Done::
	msgbox Alola_Malie_EventScript_TaleAether_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Alola_Malie_EventScript_TaleAether_Go::
	closemessage
	setdynamicwarp MAP_ALOLA_MALIE, 31, 19
	warp MAP_ALOLA_MALIE_AETHER, 5, 18
	waitstate
	release
	end

Alola_Malie_EventScript_TaleAether_Text::
	.string "GLADION: Levaram a LILLIE. A minha\n"
	.string "IRMÃ. E a LUSAMINE... é a nossa mãe.\p"
	.string "Ela quer usar o NEBBY para abrir o céu.\n"
	.string "Isso vai matá-lo!\p"
	.string "Eu tenho um barco. Eu não peço ajuda\n"
	.string "para ninguém. Estou pedindo para você.$"

Alola_Malie_EventScript_TaleAether_Again::
	.string "GLADION: Quer voltar à ilha da AETHER?$"

Alola_Malie_ShowPorcas::
	goto_if_set FLAG_ALOLA_TALE_PORCAS, Alola_Malie_HidePorcas
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Malie_HidePorcas
	clearflag FLAG_TEMP_15
	return

Alola_Malie_HidePorcas::
	setflag FLAG_TEMP_15
	return

Alola_Malie_EventScript_TalePorcas::
	lock
	faceplayer
	msgbox Alola_Malie_EventScript_TalePorcas_Text, MSGBOX_DEFAULT
	givemon SPECIES_MELTAN, 679
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Malie_EventScript_TalePorcas_Got0
	waitmessage
	waitfanfare
	givemon SPECIES_MELMETAL, 679
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Malie_EventScript_TalePorcas_Got1
	waitmessage
	waitfanfare
	msgbox Alola_Malie_EventScript_TalePorcas_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_PORCAS
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Malie_EventScript_TalePorcas_Text::
	.string "Sumiram todas as minhas porcas e\n"
	.string "parafusos! Sabe quem comeu? ESTE aqui!\p"
	.string "E a família inteira veio atrás. Um\n"
	.string "grandão, feito de porcas derretidas,\l"
	.string "gostou de você. Leva os dois!$"

Alola_Malie_EventScript_TalePorcas_After::
	.string "Agora eu uso cola.$"

Alola_Malie_EventScript_TalePorcas_Got0::
	.string "{PLAYER} recebeu MELTAN!$"

Alola_Malie_EventScript_TalePorcas_Got1::
	.string "{PLAYER} recebeu MELMETAL!$"

