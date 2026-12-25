Hisui_Coracao_Casa_MapScripts::
	.byte 0

Hisui_Coracao_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_CORACAO_CASA, Hisui_Coracao_Casa_EventScript_Resident_Done
	msgbox Hisui_Coracao_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_LEEK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_CORACAO_CASA
Hisui_Coracao_Casa_EventScript_Resident_Done::
	msgbox Hisui_Coracao_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Coracao_Casa_EventScript_Resident_Text::
	.string "Achei alho-poró selvagem! Um pato\n"
	.string "bravo tentou me bater com outro igual.$"

Hisui_Coracao_Casa_EventScript_Resident_After::
	.string "O pato ainda está me olhando.$"

