Sinnoh_Canalave_MapScripts::
	.byte 0

Sinnoh_Canalave_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Sinnoh_Canalave_EventScript_Sign1::
	msgbox Sinnoh_Canalave_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Canalave_EventScript_Sign1_Text::
	.string "CANALAVE\p"
	.string "A cidade portuária do canal.$"

Sinnoh_Canalave_EventScript_Sign2::
	msgbox Sinnoh_Canalave_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Canalave_EventScript_Sign2_Text::
	.string "GINÁSIO DE CANALAVE\p"
	.string "LÍDER: BYRON\p"
	.string "O homem de corpo de aço!$"

Sinnoh_Canalave_EventScript_Npc1::
	msgbox Sinnoh_Canalave_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_EventScript_Npc1_Text::
	.string "O BYRON é pai do ROARK. No Natal eles\n"
	.string "trocam picaretas.$"

Sinnoh_Canalave_EventScript_Npc2::
	msgbox Sinnoh_Canalave_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_EventScript_Npc2_Text::
	.string "De noite, dizem, uma estalagem fechada\n"
	.string "chama pelo seu nome.$"

Sinnoh_Canalave_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PRINPLUP, CRY_MODE_NORMAL
	msgbox Sinnoh_Canalave_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Canalave_EventScript_Pet1_Text::
	.string "Prin! (Muito orgulhoso.)$"

