Kalos_Coumarine_Porto_MapScripts::
	.byte 0

Kalos_Coumarine_Porto_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_COUMARINE_PORTO, Kalos_Coumarine_Porto_EventScript_Resident_Done
	msgbox Kalos_Coumarine_Porto_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_COUMARINE_PORTO
Kalos_Coumarine_Porto_EventScript_Resident_Done::
	msgbox Kalos_Coumarine_Porto_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Coumarine_Porto_EventScript_Resident_Text::
	.string "Hóspede esquecido, brinde seu! Isto é\n"
	.string "pesado demais para o cabide.$"

Kalos_Coumarine_Porto_EventScript_Resident_After::
	.string "O serviço de quarto vai até meia-noite.$"

