Unova_Striaton_MapScripts::
	.byte 0

Unova_Striaton_EventScript_Sign1::
	msgbox Unova_Striaton_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Striaton_EventScript_Sign1_Text::
	.string "STRIATON\p"
	.string "Cidade dos três irmãos.$"

Unova_Striaton_EventScript_Sign2::
	msgbox Unova_Striaton_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Striaton_EventScript_Sign2_Text::
	.string "GINÁSIO DE STRIATON\p"
	.string "LÍDER: CILAN\p"
	.string "Conhecedor de sabores e de tipos!$"

Unova_Striaton_EventScript_GateW::
	msgbox Unova_Striaton_EventScript_GateW_Text, MSGBOX_NPC
	end

Unova_Striaton_EventScript_GateW_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 1 INSÍGNIA pode passar com\n"
	.string "capacete!$"

Unova_Striaton_EventScript_Npc1::
	msgbox Unova_Striaton_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Striaton_EventScript_Npc1_Text::
	.string "O GINÁSIO é um restaurante. Você luta e\n"
	.string "depois come a sobremesa.$"

Unova_Striaton_EventScript_Npc2::
	msgbox Unova_Striaton_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Striaton_EventScript_Npc2_Text::
	.string "No jardim dos sonhos tem uma fumacinha\n"
	.string "cor-de-rosa!$"

Unova_Striaton_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PANSAGE, CRY_MODE_NORMAL
	msgbox Unova_Striaton_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Striaton_EventScript_Pet1_Text::
	.string "Pan! Pansage!$"

