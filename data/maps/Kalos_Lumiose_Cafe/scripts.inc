Kalos_Lumiose_Cafe_MapScripts::
	.byte 0

Kalos_Lumiose_Cafe_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_LUMIOSE_CAFE, Kalos_Lumiose_Cafe_EventScript_Resident_Done
	msgbox Kalos_Lumiose_Cafe_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_PIXIE_PLATE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_LUMIOSE_CAFE
Kalos_Lumiose_Cafe_EventScript_Resident_Done::
	msgbox Kalos_Lumiose_Cafe_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Lumiose_Cafe_EventScript_Resident_Text::
	.string "Este prato veio com o café e ninguém\n"
	.string "pediu.\p"
	.string "Ele brilha cor-de-rosa. Não combina com\n"
	.string "a louça.$"

Kalos_Lumiose_Cafe_EventScript_Resident_After::
	.string "O café da casa é o melhor. Sou eu que\n"
	.string "faço.$"

