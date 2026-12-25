Sinnoh_Snowpoint_Templo_MapScripts::
	.byte 0

Sinnoh_Snowpoint_Templo_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_SNOWPOINT_TEMPLO, Sinnoh_Snowpoint_Templo_EventScript_Resident_Done
	msgbox Sinnoh_Snowpoint_Templo_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_ICIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_SNOWPOINT_TEMPLO
Sinnoh_Snowpoint_Templo_EventScript_Resident_Done::
	msgbox Sinnoh_Snowpoint_Templo_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Snowpoint_Templo_EventScript_Resident_Text::
	.string "O templo nos ensina a esperar. Este\n"
	.string "cristal esperou por você.$"

Sinnoh_Snowpoint_Templo_EventScript_Resident_After::
	.string "O gigante sonha. Não o acorde sem\n"
	.string "motivo.$"

