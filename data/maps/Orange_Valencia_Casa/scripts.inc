Orange_Valencia_Casa_MapScripts::
	.byte 0

Orange_Valencia_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_GIFT_VALENCIA_CASA, Orange_Valencia_Casa_EventScript_Resident_Done
	msgbox Orange_Valencia_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_ROWLET, 90
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Orange_Valencia_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ORANGE_GIFT_VALENCIA_CASA
Orange_Valencia_Casa_EventScript_Resident_Done::
	msgbox Orange_Valencia_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Orange_Valencia_Casa_EventScript_Resident_Text::
	.string "Este filhote veio num navio de ALOLA e\n"
	.string "não para de olhar o mar.\p"
	.string "Leve ele com você. Vocês dois gostam de\n"
	.string "viajar!$"

Orange_Valencia_Casa_EventScript_Resident_After::
	.string "ROWLET dorme de dia. Não estranhe!$"

Orange_Valencia_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu ROWLET!$"

