Galar_Hammerlocke_MapScripts::
	.byte 0

Galar_Hammerlocke_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign1::
	msgbox Galar_Hammerlocke_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign1_Text::
	.string "HAMMERLOCKE\p"
	.string "A muralha que virou cidade.$"

Galar_Hammerlocke_EventScript_Sign2::
	msgbox Galar_Hammerlocke_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign2_Text::
	.string "ESTÁDIO DE HAMMERLOCKE\p"
	.string "LÍDER: RAIHAN\p"
	.string "O dragão das selfies!$"

Galar_Hammerlocke_EventScript_GateE::
	msgbox Galar_Hammerlocke_EventScript_GateE_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_GateE_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 5 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Galar_Hammerlocke_EventScript_GateN::
	msgbox Galar_Hammerlocke_EventScript_GateN_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 8 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Galar_Hammerlocke_EventScript_Npc1::
	msgbox Galar_Hammerlocke_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_Npc1_Text::
	.string "No cofre há tapeçarias: dois heróis, uma\n"
	.string "espada, um escudo.$"

Galar_Hammerlocke_EventScript_Npc2::
	msgbox Galar_Hammerlocke_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_Npc2_Text::
	.string "Tirei uma foto com o RAIHAN! Ele tirou\n"
	.string "outra de mim tirando a foto.$"

Galar_Hammerlocke_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CORVIKNIGHT, CRY_MODE_NORMAL
	msgbox Galar_Hammerlocke_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Hammerlocke_EventScript_Pet1_Text::
	.string "Craa! (Táxi disponível.)$"

