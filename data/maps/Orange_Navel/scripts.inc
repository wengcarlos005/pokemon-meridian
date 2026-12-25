Orange_Navel_MapScripts::
	.byte 0

Orange_Navel_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Orange_Navel_EventScript_Sign1::
	msgbox Orange_Navel_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Navel_EventScript_Sign1_Text::
	.string "ILHA NAVEL\p"
	.string "A montanha que toca as nuvens.$"

Orange_Navel_EventScript_Sign2::
	msgbox Orange_Navel_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Orange_Navel_EventScript_Sign2_Text::
	.string "GINÁSIO DE NAVEL\p"
	.string "LÍDER: DANNY\p"
	.string "Suba sem ajuda. Se conseguir!$"

Orange_Navel_EventScript_GateE::
	msgbox Orange_Navel_EventScript_GateE_Text, MSGBOX_NPC
	end

Orange_Navel_EventScript_GateE_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 2 INSÍGNIAs.$"

Orange_Navel_EventScript_Npc1::
	msgbox Orange_Navel_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Navel_EventScript_Npc1_Text::
	.string "DANNY subiu a montanha a pé, no gelo, só\n"
	.string "para tomar um café lá em cima.$"

Orange_Navel_EventScript_Npc2::
	msgbox Orange_Navel_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Navel_EventScript_Npc2_Text::
	.string "Em cima neva e embaixo faz sol. Eu nunca\n"
	.string "sei que roupa usar!$"

Orange_Navel_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NIDOQUEEN, CRY_MODE_NORMAL
	msgbox Orange_Navel_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Navel_EventScript_Pet1_Text::
	.string "Niiido!$"

