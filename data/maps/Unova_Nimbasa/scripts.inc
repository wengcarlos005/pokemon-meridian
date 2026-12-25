Unova_Nimbasa_MapScripts::
	.byte 0

Unova_Nimbasa_EventScript_Sign1::
	msgbox Unova_Nimbasa_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Nimbasa_EventScript_Sign1_Text::
	.string "NIMBASA\p"
	.string "A cidade que não apaga as luzes.$"

Unova_Nimbasa_EventScript_Sign2::
	msgbox Unova_Nimbasa_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Nimbasa_EventScript_Sign2_Text::
	.string "GINÁSIO DE NIMBASA\p"
	.string "LÍDER: ELESA\p"
	.string "A bela que brilha e dá choque!$"

Unova_Nimbasa_EventScript_GateW::
	msgbox Unova_Nimbasa_EventScript_GateW_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_GateW_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Unova_Nimbasa_EventScript_GateN::
	msgbox Unova_Nimbasa_EventScript_GateN_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_GateN_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 7 INSÍGNIAs.$"

Unova_Nimbasa_EventScript_Npc1::
	msgbox Unova_Nimbasa_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_Npc1_Text::
	.string "A roda-gigante para lá no alto. Ótimo\n"
	.string "para conversas sérias.$"

Unova_Nimbasa_EventScript_Npc2::
	msgbox Unova_Nimbasa_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_Npc2_Text::
	.string "O metrô de batalha sai a cada sete\n"
	.string "vitórias.$"

Unova_Nimbasa_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EMOLGA, CRY_MODE_NORMAL
	msgbox Unova_Nimbasa_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Nimbasa_EventScript_Pet1_Text::
	.string "Emol! (Plana até o seu ombro.)$"

