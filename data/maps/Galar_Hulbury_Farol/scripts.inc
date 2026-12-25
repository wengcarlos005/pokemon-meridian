Galar_Hulbury_Farol_MapScripts::
	.byte 0

Galar_Hulbury_Farol_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_HULBURY_FAROL, Galar_Hulbury_Farol_EventScript_Resident_Done
	msgbox Galar_Hulbury_Farol_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_BLASTOISINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_HULBURY_FAROL
Galar_Hulbury_Farol_EventScript_Resident_Done::
	msgbox Galar_Hulbury_Farol_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Hulbury_Farol_EventScript_Resident_Text::
	.string "O farol tem noventa degraus. Achei isto\n"
	.string "no degrau quarenta e dois.$"

Galar_Hulbury_Farol_EventScript_Resident_After::
	.string "Descer é mais fácil. Cair, mais ainda.$"

