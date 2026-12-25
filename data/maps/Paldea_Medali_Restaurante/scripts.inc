Paldea_Medali_Restaurante_MapScripts::
	.byte 0

Paldea_Medali_Restaurante_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_MEDALI_RESTAURANTE, Paldea_Medali_Restaurante_EventScript_Resident_Done
	msgbox Paldea_Medali_Restaurante_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_NORMALIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_MEDALI_RESTAURANTE
Paldea_Medali_Restaurante_EventScript_Resident_Done::
	msgbox Paldea_Medali_Restaurante_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Medali_Restaurante_EventScript_Resident_Text::
	.string "Bolinhos grelhados, médio, com limão!\n"
	.string "...Era a senha!\p"
	.string "O prêmio da casa é este cristal.$"

Paldea_Medali_Restaurante_EventScript_Resident_After::
	.string "O LARRY paga em moedinhas.$"

