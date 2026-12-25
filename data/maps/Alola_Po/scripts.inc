Alola_Po_MapScripts::
	.byte 0

Alola_Po_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Po_EventScript_Sign1::
	msgbox Alola_Po_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Po_EventScript_Sign1_Text::
	.string "PO\p"
	.string "(Pichado: CAVEIRA É VIDA, YO!)$"

Alola_Po_EventScript_Npc1::
	msgbox Alola_Po_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Po_EventScript_Npc1_Text::
	.string "Eu fiquei. Alguém precisava ficar. Quer\n"
	.string "um chá?$"

Alola_Po_EventScript_Npc2::
	msgbox Alola_Po_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Po_EventScript_Npc2_Text::
	.string "Aqui a chuva não para. Nem a música\n"
	.string "alta.$"

Alola_Po_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GOLISOPOD, CRY_MODE_NORMAL
	msgbox Alola_Po_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Po_EventScript_Pet1_Text::
	.string "Kssh. (Encosta e finge que não ligou.)$"

