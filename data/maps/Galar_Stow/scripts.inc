Galar_Stow_MapScripts::
	.byte 0

Galar_Stow_EventScript_Sign1::
	msgbox Galar_Stow_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Stow_EventScript_Sign1_Text::
	.string "STOW ON SIDE\p"
	.string "Feira, ruínas e um mural suspeito.$"

Galar_Stow_EventScript_Sign2::
	msgbox Galar_Stow_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Stow_EventScript_Sign2_Text::
	.string "GINÁSIO DE STOW\p"
	.string "LÍDER: BEA\p"
	.string "Punhos que não tremem!$"

Galar_Stow_EventScript_GateN::
	msgbox Galar_Stow_EventScript_GateN_Text, MSGBOX_NPC
	end

Galar_Stow_EventScript_GateN_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Galar_Stow_EventScript_Npc1::
	msgbox Galar_Stow_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Stow_EventScript_Npc1_Text::
	.string "O mural antigo parece pintado por uma\n"
	.string "criança. Porque foi.$"

Galar_Stow_EventScript_Npc2::
	msgbox Galar_Stow_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Stow_EventScript_Npc2_Text::
	.string "A BEA não come doce na frente dos fãs.\n"
	.string "Só escondida.$"

Galar_Stow_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RUNERIGUS, CRY_MODE_NORMAL
	msgbox Galar_Stow_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Stow_EventScript_Pet1_Text::
	.string "Rrr... (Não toque.)$"

