Hisui_Grande_MapScripts::
	.byte 0

Hisui_Grande_EventScript_Sign1::
	msgbox Hisui_Grande_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Grande_EventScript_Sign1_Text::
	.string "ARENA DA ÁRVORE GRANDE\p"
	.string "Morada de KLEAVOR.$"

Hisui_Grande_EventScript_Sign2::
	msgbox Hisui_Grande_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Grande_EventScript_Sign2_Text::
	.string "GUARDIÃO: LIAN\p"
	.string "O menino do machado de pedra!$"

Hisui_Grande_EventScript_Npc1::
	msgbox Hisui_Grande_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Grande_EventScript_Npc1_Text::
	.string "O LIAN tem doze anos e conversa com um\n"
	.string "machado vivo.$"

Hisui_Grande_EventScript_Npc2::
	msgbox Hisui_Grande_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Grande_EventScript_Npc2_Text::
	.string "Quando o raio caiu, o KLEAVOR partiu\n"
	.string "esta pedra ao meio. E a outra também.$"

Hisui_Grande_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SCYTHER, CRY_MODE_NORMAL
	msgbox Hisui_Grande_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Grande_EventScript_Pet1_Text::
	.string "Saaai! (Treina os golpes.)$"

