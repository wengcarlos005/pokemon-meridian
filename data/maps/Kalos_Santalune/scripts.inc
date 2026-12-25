Kalos_Santalune_MapScripts::
	.byte 0

Kalos_Santalune_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Santalune_EventScript_Sign1::
	msgbox Kalos_Santalune_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Santalune_EventScript_Sign1_Text::
	.string "SANTALUNE\p"
	.string "A cidade com aroma de história.$"

Kalos_Santalune_EventScript_Sign2::
	msgbox Kalos_Santalune_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Santalune_EventScript_Sign2_Text::
	.string "GINÁSIO DE SANTALUNE\p"
	.string "LÍDER: VIOLA\p"
	.string "Fotógrafa de insetos!$"

Kalos_Santalune_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Kalos_Santalune_EventScript_GateN_Open
	msgbox Kalos_Santalune_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Santalune_EventScript_GateN_Open::
	setflag FLAG_KALOS_GATE_ROTA4
	goto Regions_EventScript_GateOpens

Kalos_Santalune_EventScript_GateN_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 1 INSÍGNIA pode passar com\n"
	.string "capacete!$"

Kalos_Santalune_EventScript_Npc1::
	msgbox Kalos_Santalune_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Santalune_EventScript_Npc1_Text::
	.string "A VIOLA nunca pisca. Nem quando perde.$"

Kalos_Santalune_EventScript_Npc2::
	msgbox Kalos_Santalune_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Santalune_EventScript_Npc2_Text::
	.string "Eu ando de patins até em casa. A minha\n"
	.string "mãe odeia.$"

Kalos_Santalune_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LITLEO, CRY_MODE_NORMAL
	msgbox Kalos_Santalune_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Santalune_EventScript_Pet1_Text::
	.string "Grau! (Tenta parecer bravo.)$"

