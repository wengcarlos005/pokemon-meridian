Orange_Trovita_Casa_MapScripts::
	.byte 0

Orange_Trovita_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_GIFT_TROVITA_CASA, Orange_Trovita_Casa_EventScript_Resident_Done
	msgbox Orange_Trovita_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_ELECTRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ORANGE_GIFT_TROVITA_CASA
Orange_Trovita_Casa_EventScript_Resident_Done::
	msgbox Orange_Trovita_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Orange_Trovita_Casa_EventScript_Resident_Text::
	.string "A minha neta trouxe este cristal de\n"
	.string "ALOLA. Ele dança sozinho na gaveta!\p"
	.string "Leva, vai. Preciso dormir.$"

Orange_Trovita_Casa_EventScript_Resident_After::
	.string "Agora a gaveta está quietinha.\n"
	.string "Obrigada!$"

