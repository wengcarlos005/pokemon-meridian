Unova_Opelucid_Casa2_MapScripts::
	.byte 0

Unova_Opelucid_Casa2_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_OPELUCID_CASA2, Unova_Opelucid_Casa2_EventScript_Resident_Done
	msgbox Unova_Opelucid_Casa2_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_DRAGON_FANG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_OPELUCID_CASA2
Unova_Opelucid_Casa2_EventScript_Resident_Done::
	msgbox Unova_Opelucid_Casa2_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Opelucid_Casa2_EventScript_Resident_Text::
	.string "O DRAYDEN perdeu esta presa ensaiando\n"
	.string "um discurso. Coisa de prefeito.$"

Unova_Opelucid_Casa2_EventScript_Resident_After::
	.string "O discurso durou três horas.$"

