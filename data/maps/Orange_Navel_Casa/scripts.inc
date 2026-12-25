Orange_Navel_Casa_MapScripts::
	.byte 0

Orange_Navel_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_GIFT_NAVEL_CASA, Orange_Navel_Casa_EventScript_Resident_Done
	msgbox Orange_Navel_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_SPRIGATITO, 96
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Orange_Navel_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ORANGE_GIFT_NAVEL_CASA
Orange_Navel_Casa_EventScript_Resident_Done::
	msgbox Orange_Navel_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Orange_Navel_Casa_EventScript_Resident_Text::
	.string "Ela apareceu na minha rede de pesca,\n"
	.string "brava e cheirosa!\p"
	.string "Dizem que é de PALDEA. Quer cuidar dela?$"

Orange_Navel_Casa_EventScript_Resident_After::
	.string "Se ela fingir que não liga para você, é\n"
	.string "porque gosta.$"

Orange_Navel_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu SPRIGATITO!$"

