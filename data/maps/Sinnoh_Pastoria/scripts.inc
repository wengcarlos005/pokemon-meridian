Sinnoh_Pastoria_MapScripts::
	.byte 0

Sinnoh_Pastoria_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign1::
	msgbox Sinnoh_Pastoria_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign1_Text::
	.string "PASTORIA\p"
	.string "Cidade do grande pântano.$"

Sinnoh_Pastoria_EventScript_Sign2::
	msgbox Sinnoh_Pastoria_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign2_Text::
	.string "GINÁSIO DE PASTORIA\p"
	.string "LÍDER: CRASHER WAKE\p"
	.string "O mascarado das águas!$"

Sinnoh_Pastoria_EventScript_GateE::
	msgbox Sinnoh_Pastoria_EventScript_GateE_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_GateE_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 7 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Sinnoh_Pastoria_EventScript_Npc1::
	msgbox Sinnoh_Pastoria_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_Npc1_Text::
	.string "WAAAAKE! WAAAAKE! Desculpa. É o meu\n"
	.string "jeito de dizer oi.$"

Sinnoh_Pastoria_EventScript_Npc2::
	msgbox Sinnoh_Pastoria_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_Npc2_Text::
	.string "Perdi uma bota no pântano. E a outra\n"
	.string "também.$"

Sinnoh_Pastoria_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	msgbox Sinnoh_Pastoria_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Pastoria_EventScript_Pet1_Text::
	.string "Croa... gunk. (Olhar de lado.)$"

