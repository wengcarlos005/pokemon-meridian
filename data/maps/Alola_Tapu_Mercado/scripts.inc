Alola_Tapu_Mercado_MapScripts::
	.byte 0

Alola_Tapu_Mercado_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_TAPU_MERCADO, Alola_Tapu_Mercado_EventScript_Resident_Done
	msgbox Alola_Tapu_Mercado_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_MIMIKIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_TAPU_MERCADO
Alola_Tapu_Mercado_EventScript_Resident_Done::
	msgbox Alola_Tapu_Mercado_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Tapu_Mercado_EventScript_Resident_Text::
	.string "As prateleiras estão vazias, mas isto\n"
	.string "apareceu no caixa.\p"
	.string "E eu trabalho sozinho... certo?$"

Alola_Tapu_Mercado_EventScript_Resident_After::
	.string "Se ouvir passinhos, sorria. Ele só quer\n"
	.string "amigos.$"

