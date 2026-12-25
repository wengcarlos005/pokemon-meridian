Sinnoh_Pastoria_Casa_MapScripts::
	.byte 0

Sinnoh_Pastoria_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_PASTORIA_CASA, Sinnoh_Pastoria_Casa_EventScript_Resident_Done
	msgbox Sinnoh_Pastoria_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GROUNDIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_PASTORIA_CASA
Sinnoh_Pastoria_Casa_EventScript_Resident_Done::
	msgbox Sinnoh_Pastoria_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Pastoria_Casa_EventScript_Resident_Text::
	.string "O brejo devolveu isto depois da chuva.\p"
	.string "O brejo sempre devolve, mas só o que\n"
	.string "quer.$"

Sinnoh_Pastoria_Casa_EventScript_Resident_After::
	.string "Ainda espero que devolva o meu chapéu.$"

