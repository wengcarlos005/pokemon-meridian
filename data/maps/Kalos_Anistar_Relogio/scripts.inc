Kalos_Anistar_Relogio_MapScripts::
	.byte 0

Kalos_Anistar_Relogio_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_ANISTAR_RELOGIO, Kalos_Anistar_Relogio_EventScript_Resident_Done
	msgbox Kalos_Anistar_Relogio_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_SOLGANIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_ANISTAR_RELOGIO
Kalos_Anistar_Relogio_EventScript_Resident_Done::
	msgbox Kalos_Anistar_Relogio_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Anistar_Relogio_EventScript_Resident_Text::
	.string "O relógio soltou uma lasca que brilha\n"
	.string "como o SOL.\p"
	.string "Um viajante de ALOLA disse que ela tem\n"
	.string "dono. Leve até lá!$"

Kalos_Anistar_Relogio_EventScript_Resident_After::
	.string "O cosmo é grande, mas as coisas se\n"
	.string "encontram.$"

