Unova_Icirrus_Casa_MapScripts::
	.byte 0

Unova_Icirrus_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_ICIRRUS_CASA, Unova_Icirrus_Casa_EventScript_Resident_Done
	msgbox Unova_Icirrus_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_DRAGONIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_ICIRRUS_CASA
Unova_Icirrus_Casa_EventScript_Resident_Done::
	msgbox Unova_Icirrus_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Icirrus_Casa_EventScript_Resident_Text::
	.string "Eu treinava na torre quando este\n"
	.string "cristal caiu do teto.\p"
	.string "Quase me acertou. É sinal de que não era\n"
	.string "para mim.$"

Unova_Icirrus_Casa_EventScript_Resident_After::
	.string "Agora eu treino de capacete.$"

