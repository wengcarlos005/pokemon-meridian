Unova_Castelia_MapScripts::
	.byte 0

Unova_Castelia_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign1::
	msgbox Unova_Castelia_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign1_Text::
	.string "CASTELIA\p"
	.string "A cidade que toca as nuvens.$"

Unova_Castelia_EventScript_Sign2::
	msgbox Unova_Castelia_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign2_Text::
	.string "GINÁSIO DE CASTELIA\p"
	.string "LÍDER: BURGH\p"
	.string "Artista de insetos premium!$"

Unova_Castelia_EventScript_GateN::
	msgbox Unova_Castelia_EventScript_GateN_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_GateN_Text::
	.string "PLASMA: Alto! Os POKéMON precisam ser\n"
	.string "libertados. Comece pelos seus!$"

Unova_Castelia_EventScript_Npc1::
	msgbox Unova_Castelia_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_Npc1_Text::
	.string "Com licença! Com licença! Estou\n"
	.string "atrasado! Com licença!$"

Unova_Castelia_EventScript_Npc2::
	msgbox Unova_Castelia_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_Npc2_Text::
	.string "Homens de capuz entram naquele prédio\n"
	.string "e não saem. Deve ser uma reunião longa.$"

Unova_Castelia_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TRUBBISH, CRY_MODE_NORMAL
	msgbox Unova_Castelia_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Castelia_EventScript_Pet1_Text::
	.string "Trubb! (Fedidinho e feliz.)$"

