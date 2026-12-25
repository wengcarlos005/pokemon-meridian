Paldea_Montenevera_Casa_MapScripts::
	.byte 0

Paldea_Montenevera_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_MONTENEVERA_CASA, Paldea_Montenevera_Casa_EventScript_Resident_Done
	msgbox Paldea_Montenevera_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GHOSTIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_MONTENEVERA_CASA
Paldea_Montenevera_Casa_EventScript_Resident_Done::
	msgbox Paldea_Montenevera_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Montenevera_Casa_EventScript_Resident_Text::
	.string "A RYME jogou isto para a plateia e caiu\n"
	.string "no meu chocolate quente.$"

Paldea_Montenevera_Casa_EventScript_Resident_After::
	.string "Yo. Eu também sei rimar. Neve, leve...\n"
	.string "breve.$"

