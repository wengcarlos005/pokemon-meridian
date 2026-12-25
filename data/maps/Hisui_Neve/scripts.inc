Hisui_Neve_MapScripts::
	.byte 0

Hisui_Neve_EventScript_Sign1::
	msgbox Hisui_Neve_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Neve_EventScript_Sign1_Text::
	.string "ACAMPAMENTO DO CLÃ PÉROLA\p"
	.string "O espaço é infinito.$"

Hisui_Neve_EventScript_Sign2::
	msgbox Hisui_Neve_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Neve_EventScript_Sign2_Text::
	.string "ARENA DO ICEBERG\p"
	.string "GUARDIÃO: GAERIC\p"
	.string "Sem camisa a menos vinte!$"

Hisui_Neve_EventScript_Npc1::
	msgbox Hisui_Neve_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Neve_EventScript_Npc1_Text::
	.string "A nossa chefe IRIDA tem um GLACEON e\n"
	.string "um sonho: conversar com o ADAMAN sem\l"
	.string "brigar.$"

Hisui_Neve_EventScript_Npc2::
	msgbox Hisui_Neve_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Neve_EventScript_Npc2_Text::
	.string "O GAERIC disse que o frio é um amigo que\n"
	.string "grita.$"

Hisui_Neve_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BRAVIARY_HISUI, CRY_MODE_NORMAL
	msgbox Hisui_Neve_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Neve_EventScript_Pet1_Text::
	.string "Braaaaa! (O chão treme.)$"

