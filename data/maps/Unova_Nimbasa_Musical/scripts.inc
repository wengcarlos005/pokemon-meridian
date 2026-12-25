Unova_Nimbasa_Musical_MapScripts::
	.byte 0

Unova_Nimbasa_Musical_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_NIMBASA_MUSICAL, Unova_Nimbasa_Musical_EventScript_Resident_Done
	msgbox Unova_Nimbasa_Musical_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_FAIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_NIMBASA_MUSICAL
Unova_Nimbasa_Musical_EventScript_Resident_Done::
	msgbox Unova_Nimbasa_Musical_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Nimbasa_Musical_EventScript_Resident_Text::
	.string "Palco, luzes, aplausos! O meu CLEFABLE\n"
	.string "usou isto no musical.\p"
	.string "Ele se aposentou como estrela. A sua\n"
	.string "vez!$"

Unova_Nimbasa_Musical_EventScript_Resident_After::
	.string "Não esqueça a reverência no final.$"

