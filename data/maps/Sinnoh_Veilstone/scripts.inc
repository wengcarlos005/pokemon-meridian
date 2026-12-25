Sinnoh_Veilstone_MapScripts::
	.byte 0

Sinnoh_Veilstone_EventScript_Sign1::
	msgbox Sinnoh_Veilstone_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Veilstone_EventScript_Sign1_Text::
	.string "VEILSTONE\p"
	.string "Cidade talhada na pedra.$"

Sinnoh_Veilstone_EventScript_Sign2::
	msgbox Sinnoh_Veilstone_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Veilstone_EventScript_Sign2_Text::
	.string "GINÁSIO DE VEILSTONE\p"
	.string "LÍDER: MAYLENE\p"
	.string "A lutadora de pés descalços!$"

Sinnoh_Veilstone_EventScript_GateS::
	msgbox Sinnoh_Veilstone_EventScript_GateS_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_EventScript_GateS_Text::
	.string "GALÁCTICO: Estrada fechada por ordem\n"
	.string "do senhor CYRUS. O universo está em\l"
	.string "obras.$"

Sinnoh_Veilstone_EventScript_Npc1::
	msgbox Sinnoh_Veilstone_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_EventScript_Npc1_Text::
	.string "Aquele prédio cheio de espinhos? É a\n"
	.string "EQUIPE GALÁCTICA. Energia limpa, dizem.$"

Sinnoh_Veilstone_EventScript_Npc2::
	msgbox Sinnoh_Veilstone_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_EventScript_Npc2_Text::
	.string "Os homens de cabelo azul não sorriem\n"
	.string "nunca.$"

Sinnoh_Veilstone_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LUCARIO, CRY_MODE_NORMAL
	msgbox Sinnoh_Veilstone_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Veilstone_EventScript_Pet1_Text::
	.string "Grrau. (Ele sente a sua aura.)$"

