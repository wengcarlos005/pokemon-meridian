Galar_Wyndon_MapScripts::
	.byte 0

Galar_Wyndon_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Wyndon_EventScript_Sign1::
	msgbox Galar_Wyndon_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Wyndon_EventScript_Sign1_Text::
	.string "WYNDON\p"
	.string "A capital de GALAR.$"

Galar_Wyndon_EventScript_Sign2::
	msgbox Galar_Wyndon_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Wyndon_EventScript_Sign2_Text::
	.string "ESTÁDIO DE WYNDON\p"
	.string "COPA DOS CAMPEÕES HOJE!$"

Galar_Wyndon_EventScript_Npc1::
	msgbox Galar_Wyndon_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Wyndon_EventScript_Npc1_Text::
	.string "Cem mil pessoas no estádio! E o LEON\n"
	.string "está perdido no metrô!$"

Galar_Wyndon_EventScript_Npc2::
	msgbox Galar_Wyndon_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Wyndon_EventScript_Npc2_Text::
	.string "A roda-gigante fecha durante a final.\n"
	.string "Todo mundo quer ver.$"

Galar_Wyndon_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_YAMPER, CRY_MODE_NORMAL
	msgbox Galar_Wyndon_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Wyndon_EventScript_Pet1_Text::
	.string "Yamp! (Persegue a sua bola.)$"

