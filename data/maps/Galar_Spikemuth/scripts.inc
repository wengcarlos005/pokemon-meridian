Galar_Spikemuth_MapScripts::
	.byte 0

Galar_Spikemuth_EventScript_Sign1::
	msgbox Galar_Spikemuth_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Spikemuth_EventScript_Sign1_Text::
	.string "SPIKEMUTH\p"
	.string "Sem DYNAMAX. Só barulho!$"

Galar_Spikemuth_EventScript_Sign2::
	msgbox Galar_Spikemuth_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Spikemuth_EventScript_Sign2_Text::
	.string "GINÁSIO DE SPIKEMUTH\p"
	.string "LÍDER: PIERS\p"
	.string "A voz que não pede bis!$"

Galar_Spikemuth_EventScript_Npc1::
	msgbox Galar_Spikemuth_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Spikemuth_EventScript_Npc1_Text::
	.string "A EQUIPE YELL só quer que a MARNIE\n"
	.string "ganhe. A gente ama a MARNIE!$"

Galar_Spikemuth_EventScript_Npc2::
	msgbox Galar_Spikemuth_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Spikemuth_EventScript_Npc2_Text::
	.string "O presidente mandou todo mundo mudar\n"
	.string "de cidade. O PIERS mandou ele passear.$"

Galar_Spikemuth_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MORPEKO_HANGRY, CRY_MODE_NORMAL
	msgbox Galar_Spikemuth_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Spikemuth_EventScript_Pet1_Text::
	.string "Grrr! (Está com fome.)$"

