Kalos_Shalour_MapScripts::
	.byte 0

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
	msgbox Kalos_Shalour_EventScript_GateE_Text, MSGBOX_NPC
	end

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

