Paldea_Porto_MapScripts::
	.byte 0

Paldea_Porto_EventScript_Sign1::
	msgbox Paldea_Porto_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Porto_EventScript_Sign1_Text::
	.string "PORTO MARINADA\p"
	.string "Leilão todo dia. Lance alto!$"

Paldea_Porto_EventScript_Npc1::
	msgbox Paldea_Porto_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Porto_EventScript_Npc1_Text::
	.string "Dou-lhe uma, dou-lhe duas... Você\n"
	.string "piscou. Vendido!$"

Paldea_Porto_EventScript_Npc2::
	msgbox Paldea_Porto_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Porto_EventScript_Npc2_Text::
	.string "Uns alunos de estrela na testa tomaram\n"
	.string "aquele armazém. EQUIPE STAR, eles\l"
	.string "dizem.$"

Paldea_Porto_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TATSUGIRI_CURLY, CRY_MODE_NORMAL
	msgbox Paldea_Porto_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Porto_EventScript_Pet1_Text::
	.string "Sushi! (Não é comida. Eu acho.)$"

