Hisui_Solaceon_Casa_MapScripts::
	.byte 0

Hisui_Solaceon_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_SOLACEON_CASA, Hisui_Solaceon_Casa_EventScript_Resident_Done
	msgbox Hisui_Solaceon_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GRASSIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_SOLACEON_CASA
Hisui_Solaceon_Casa_EventScript_Resident_Done::
	msgbox Hisui_Solaceon_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Solaceon_Casa_EventScript_Resident_Text::
	.string "Os antigos chamavam isto de lágrima do\n"
	.string "céu.\p"
	.string "Lágrima seca não serve para mim. Para\n"
	.string "você, talvez.$"

Hisui_Solaceon_Casa_EventScript_Resident_After::
	.string "O charco engole passos. Pise leve.$"

