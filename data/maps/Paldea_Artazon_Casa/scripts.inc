Paldea_Artazon_Casa_MapScripts::
	.byte 0

Paldea_Artazon_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_ARTAZON_CASA, Paldea_Artazon_Casa_EventScript_Resident_Done
	msgbox Paldea_Artazon_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GRASSIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_ARTAZON_CASA
Paldea_Artazon_Casa_EventScript_Resident_Done::
	msgbox Paldea_Artazon_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Artazon_Casa_EventScript_Resident_Text::
	.string "Um visitante deixou isto dentro da\n"
	.string "minha obra. Melhorou a obra!\p"
	.string "Mas a arte precisa circular.$"

Paldea_Artazon_Casa_EventScript_Resident_After::
	.string "Vou chamar a peça de VAZIO. Dá mais\n"
	.string "dinheiro.$"

