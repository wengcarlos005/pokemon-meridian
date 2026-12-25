Orange_Mikan_Casa_MapScripts::
	.byte 0

Orange_Mikan_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_GIFT_MIKAN_CASA, Orange_Mikan_Casa_EventScript_Resident_Done
	msgbox Orange_Mikan_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ORANGE_GIFT_MIKAN_CASA
Orange_Mikan_Casa_EventScript_Resident_Done::
	msgbox Orange_Mikan_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Orange_Mikan_Casa_EventScript_Resident_Text::
	.string "Eu surfava estas ondas. Achei isto no\n"
	.string "fundo do mar.\p"
	.string "Serve melhor num treinador do que na\n"
	.string "minha gaveta.$"

Orange_Mikan_Casa_EventScript_Resident_After::
	.string "Segure firme e faça a pose. O resto é\n"
	.string "com a onda!$"

