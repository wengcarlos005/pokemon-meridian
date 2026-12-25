Paldea_Mesagoza_MapScripts::
	.byte 0

Paldea_Mesagoza_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign1::
	msgbox Paldea_Mesagoza_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign1_Text::
	.string "MESAGOZA\p"
	.string "Todas as estradas saem daqui.$"

Paldea_Mesagoza_EventScript_Sign2::
	msgbox Paldea_Mesagoza_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign2_Text::
	.string "ACADEMIA\p"
	.string "A escadaria tem 117 degraus. Boa aula!$"

Paldea_Mesagoza_EventScript_GateE::
	msgbox Paldea_Mesagoza_EventScript_GateE_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_GateE_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 1 INSÍGNIA você\n"
	.string "ajuda a gente.$"

Paldea_Mesagoza_EventScript_GateN::
	msgbox Paldea_Mesagoza_EventScript_GateN_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_GateN_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 8 INSÍGNIAs.$"

Paldea_Mesagoza_EventScript_Npc1::
	msgbox Paldea_Mesagoza_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_Npc1_Text::
	.string "Cheguei atrasada por causa da escada.\n"
	.string "De novo.$"

Paldea_Mesagoza_EventScript_Npc2::
	msgbox Paldea_Mesagoza_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_Npc2_Text::
	.string "Oeste: CORTONDO. Leste: ARTAZON. Norte:\n"
	.string "a CRATERA, mas é proibido.$"

Paldea_Mesagoza_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FIDOUGH, CRY_MODE_NORMAL
	msgbox Paldea_Mesagoza_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Mesagoza_EventScript_Pet1_Text::
	.string "Au! (Cheira a pão quente.)$"

