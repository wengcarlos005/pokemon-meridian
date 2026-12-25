Paldea_Levincia_MapScripts::
	.byte 0

Paldea_Levincia_EventScript_Sign1::
	msgbox Paldea_Levincia_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Levincia_EventScript_Sign1_Text::
	.string "LEVINCIA\p"
	.string "A cidade que nunca carrega 100%.$"

Paldea_Levincia_EventScript_Sign2::
	msgbox Paldea_Levincia_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Levincia_EventScript_Sign2_Text::
	.string "GINÁSIO DE LEVINCIA\p"
	.string "LÍDER: IONO\p"
	.string "Olá, olá, mundo!$"

Paldea_Levincia_EventScript_Npc1::
	msgbox Paldea_Levincia_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Levincia_EventScript_Npc1_Text::
	.string "Estamos ao vivo! Dá um tchau! Dois\n"
	.string "milhões de pessoas viram o seu cabelo.$"

Paldea_Levincia_EventScript_Npc2::
	msgbox Paldea_Levincia_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Levincia_EventScript_Npc2_Text::
	.string "A IONO tem dois MAGNEMITE no cabelo.\n"
	.string "São de verdade?$"

Paldea_Levincia_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BELLIBOLT, CRY_MODE_NORMAL
	msgbox Paldea_Levincia_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Levincia_EventScript_Pet1_Text::
	.string "Bélli! (A barriga acende.)$"

Paldea_Levincia_EventScript_TaleMoedas::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_TALE_MOEDAS, Paldea_Levincia_EventScript_TaleMoedas_Done
	msgbox Paldea_Levincia_EventScript_TaleMoedas_Text, MSGBOX_DEFAULT
	checkspecies SPECIES_GIMMIGHOUL_CHEST
	goto_if_eq VAR_RESULT, FALSE, Paldea_Levincia_EventScript_TaleMoedas_Later
	msgbox Paldea_Levincia_EventScript_TaleMoedas_Mid, MSGBOX_DEFAULT
	giveitem ITEM_GIMMIGHOUL_COIN, 999
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_TALE_MOEDAS
Paldea_Levincia_EventScript_TaleMoedas_Done::
	msgbox Paldea_Levincia_EventScript_TaleMoedas_After, MSGBOX_DEFAULT
	release
	end

Paldea_Levincia_EventScript_TaleMoedas_Later::
	msgbox Paldea_Levincia_EventScript_TaleMoedas_LaterText, MSGBOX_DEFAULT
	release
	end

Paldea_Levincia_EventScript_TaleMoedas_Text::
	.string "Eu coleciono moedas antigas! Dizem que\n"
	.string "um POKéMON mora num baú cheio delas.\p"
	.string "Se você me mostrar um GIMMIGHOUL, eu\n"
	.string "troco a MINHA coleção inteira por uma\l"
	.string "foto dele!$"

Paldea_Levincia_EventScript_TaleMoedas_Mid::
	.string "O BAÚ! Sorria! CLIQUE!\p"
	.string "Trato é trato: tome todas!$"

Paldea_Levincia_EventScript_TaleMoedas_LaterText::
	.string "Ele se esconde perto das ruínas, dizem.\n"
	.string "Eu espero.$"

Paldea_Levincia_EventScript_TaleMoedas_After::
	.string "Novecentas e noventa e nove moedas.\n"
	.string "Agora são dele. Dê um nível a ele e veja\l"
	.string "só!$"

