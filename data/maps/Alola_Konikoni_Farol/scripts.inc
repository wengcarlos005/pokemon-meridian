Alola_Konikoni_Farol_MapScripts::
	.byte 0

Alola_Konikoni_Farol_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_KONIKONI_FAROL, Alola_Konikoni_Farol_EventScript_Resident_Done
	msgbox Alola_Konikoni_Farol_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_SABLENITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_KONIKONI_FAROL
Alola_Konikoni_Farol_EventScript_Resident_Done::
	msgbox Alola_Konikoni_Farol_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Konikoni_Farol_EventScript_Resident_Text::
	.string "O faroleiro via um brilho lá embaixo toda\n"
	.string "noite. Era isto!$"

Alola_Konikoni_Farol_EventScript_Resident_After::
	.string "Agora o mar ficou mais escuro. E mais\n"
	.string "calmo.$"

