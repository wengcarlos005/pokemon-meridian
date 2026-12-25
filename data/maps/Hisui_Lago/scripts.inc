Hisui_Lago_MapScripts::
	.byte 0

Hisui_Lago_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Hisui_Lago_EventScript_Sign1::
	msgbox Hisui_Lago_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Lago_EventScript_Sign1_Text::
	.string "MARGEM DO LAGO VALOR\p"
	.string "Terra de URSALUNA.$"

Hisui_Lago_EventScript_Sign2::
	msgbox Hisui_Lago_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Lago_EventScript_Sign2_Text::
	.string "GUARDIÃ: CALABA\p"
	.string "A anciã que não perdoa barulho!$"

Hisui_Lago_EventScript_Npc1::
	msgbox Hisui_Lago_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Lago_EventScript_Npc1_Text::
	.string "Os velhos lembram: um raio, e as\n"
	.string "montanhas gritaram.$"

Hisui_Lago_EventScript_Npc2::
	msgbox Hisui_Lago_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Lago_EventScript_Npc2_Text::
	.string "O peixe daqui me ensinou humildade.$"

Hisui_Lago_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MUNCHLAX, CRY_MODE_NORMAL
	msgbox Hisui_Lago_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Lago_EventScript_Pet1_Text::
	.string "Munch! (Achou bolo na sua mochila.)$"

