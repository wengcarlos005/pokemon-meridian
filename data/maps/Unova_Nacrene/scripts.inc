Unova_Nacrene_MapScripts::
	.byte 0

Unova_Nacrene_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign1::
	msgbox Unova_Nacrene_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign1_Text::
	.string "NACRENE\p"
	.string "Armazéns velhos, ideias novas.$"

Unova_Nacrene_EventScript_Sign2::
	msgbox Unova_Nacrene_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Nacrene_EventScript_Sign2_Text::
	.string "MUSEU E GINÁSIO\p"
	.string "LÍDER: LENORA\p"
	.string "Arqueóloga com muita experiência!$"

Unova_Nacrene_EventScript_GateW::
	msgbox Unova_Nacrene_EventScript_GateW_Text, MSGBOX_NPC
	end

Unova_Nacrene_EventScript_GateW_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 2 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Unova_Nacrene_EventScript_Npc1::
	msgbox Unova_Nacrene_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Nacrene_EventScript_Npc1_Text::
	.string "Eu pinto só POKéMON que não existem.\n"
	.string "Ainda.$"

Unova_Nacrene_EventScript_Npc2::
	msgbox Unova_Nacrene_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Nacrene_EventScript_Npc2_Text::
	.string "O museu tem uma pedra branca que\n"
	.string "ninguém quer. Ela é quentinha.$"

Unova_Nacrene_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WATCHOG, CRY_MODE_NORMAL
	msgbox Unova_Nacrene_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Nacrene_EventScript_Pet1_Text::
	.string "Watch! (Fica de olho.)$"

