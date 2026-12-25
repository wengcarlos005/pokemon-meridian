Galar_Motostoke_MapScripts::
	.byte 0

Galar_Motostoke_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign1::
	msgbox Galar_Motostoke_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign1_Text::
	.string "MOTOSTOKE\p"
	.string "Vapor, tijolo e engrenagens.$"

Galar_Motostoke_EventScript_Sign2::
	msgbox Galar_Motostoke_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign2_Text::
	.string "GINÁSIO DE MOTOSTOKE\p"
	.string "LÍDER: KABU\p"
	.string "O veterano que ainda ferve!$"

Galar_Motostoke_EventScript_GateN::
	msgbox Galar_Motostoke_EventScript_GateN_Text, MSGBOX_NPC
	end

Galar_Motostoke_EventScript_GateN_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 3 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Galar_Motostoke_EventScript_Npc1::
	msgbox Galar_Motostoke_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Motostoke_EventScript_Npc1_Text::
	.string "As engrenagens movem os elevadores. Os\n"
	.string "elevadores movem a gente. Quem move as\l"
	.string "engrenagens?$"

Galar_Motostoke_EventScript_Npc2::
	msgbox Galar_Motostoke_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Motostoke_EventScript_Npc2_Text::
	.string "O KABU treina de toalha no pescoço às\n"
	.string "cinco da manhã.$"

Galar_Motostoke_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROLYCOLY, CRY_MODE_NORMAL
	msgbox Galar_Motostoke_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Motostoke_EventScript_Pet1_Text::
	.string "Rolrol! (Soltou uma fumacinha.)$"

