Kalos_Anistar_MapScripts::
	.byte 0

Kalos_Anistar_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Anistar_EventScript_Sign1::
	msgbox Kalos_Anistar_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Anistar_EventScript_Sign1_Text::
	.string "ANISTAR\p"
	.string "A cidade que ama ver as horas.$"

Kalos_Anistar_EventScript_Sign2::
	msgbox Kalos_Anistar_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Anistar_EventScript_Sign2_Text::
	.string "GINÁSIO DE ANISTAR\p"
	.string "LÍDER: OLYMPIA\p"
	.string "A vidente do cosmo!$"

Kalos_Anistar_EventScript_GateS::
	msgbox Kalos_Anistar_EventScript_GateS_Text, MSGBOX_NPC
	end

Kalos_Anistar_EventScript_GateS_Text::
	.string "A flor de cristal de GEOSENGE se abriu, e\n"
	.string "o céu tem riscos vermelhos! Ninguém sai\l"
	.string "da cidade até alguém parar aquilo!$"

Kalos_Anistar_EventScript_Npc1::
	msgbox Kalos_Anistar_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Anistar_EventScript_Npc1_Text::
	.string "O relógio de sol veio do espaço. É\n"
	.string "pontual do mesmo jeito.$"

Kalos_Anistar_EventScript_Npc2::
	msgbox Kalos_Anistar_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Anistar_EventScript_Npc2_Text::
	.string "Às oito da noite, o cristal brilha mais.\n"
	.string "Traga alguém especial.$"

Kalos_Anistar_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ESPURR, CRY_MODE_NORMAL
	msgbox Kalos_Anistar_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Anistar_EventScript_Pet1_Text::
	.string "... (Encara. Encara. Encara.)$"

