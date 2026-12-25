Galar_Ballonlea_MapScripts::
	.byte 0

Galar_Ballonlea_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign1::
	msgbox Galar_Ballonlea_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign1_Text::
	.string "BALLONLEA\p"
	.string "Aqui a noite é cor-de-rosa.$"

Galar_Ballonlea_EventScript_Sign2::
	msgbox Galar_Ballonlea_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign2_Text::
	.string "GINÁSIO DE BALLONLEA\p"
	.string "LÍDER: OPAL\p"
	.string "Setenta anos de palco!$"

Galar_Ballonlea_EventScript_Npc1::
	msgbox Galar_Ballonlea_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Ballonlea_EventScript_Npc1_Text::
	.string "A OPAL faz perguntas no meio da\n"
	.string "batalha. Diga que ela parece jovem!$"

Galar_Ballonlea_EventScript_Npc2::
	msgbox Galar_Ballonlea_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Ballonlea_EventScript_Npc2_Text::
	.string "Pinto só de cor-de-rosa. O resto é a\n"
	.string "floresta que decide.$"

Galar_Ballonlea_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PONYTA_GALAR, CRY_MODE_NORMAL
	msgbox Galar_Ballonlea_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Ballonlea_EventScript_Pet1_Text::
	.string "Hiii! (A crina muda de cor.)$"

