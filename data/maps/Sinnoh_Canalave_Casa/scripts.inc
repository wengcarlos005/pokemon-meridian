Sinnoh_Canalave_Casa_MapScripts::
	.byte 0

Sinnoh_Canalave_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_CANALAVE_CASA, Sinnoh_Canalave_Casa_EventScript_Resident_Done
	msgbox Sinnoh_Canalave_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_METAGROSSITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_CANALAVE_CASA
Sinnoh_Canalave_Casa_EventScript_Resident_Done::
	msgbox Sinnoh_Canalave_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Canalave_Casa_EventScript_Resident_Text::
	.string "Troquei esta pedra em HOENN por dois\n"
	.string "peixes. Peixes ótimos!\p"
	.string "Agora só quero navegar leve.$"

Sinnoh_Canalave_Casa_EventScript_Resident_After::
	.string "Os peixes estavam uma delícia, aliás.$"

