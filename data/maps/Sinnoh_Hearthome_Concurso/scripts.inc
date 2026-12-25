Sinnoh_Hearthome_Concurso_MapScripts::
	.byte 0

Sinnoh_Hearthome_Concurso_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_HEARTHOME_CONCURSO, Sinnoh_Hearthome_Concurso_EventScript_Resident_Done
	msgbox Sinnoh_Hearthome_Concurso_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_SHOCK_DRIVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_HEARTHOME_CONCURSO
Sinnoh_Hearthome_Concurso_EventScript_Resident_Done::
	msgbox Sinnoh_Hearthome_Concurso_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_Concurso_EventScript_Resident_Text::
	.string "Um rapaz de UNOVA esqueceu isto no\n"
	.string "camarim.\p"
	.string "Se um dia for lá, devolve?$"

Sinnoh_Hearthome_Concurso_EventScript_Resident_After::
	.string "UNOVA fica longe, mas você parece ir\n"
	.string "longe.$"

