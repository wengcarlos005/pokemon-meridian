Hisui_Ginkgo_Barco_MapScripts::
	.byte 0

Hisui_Ginkgo_Barco_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_GINKGO_BARCO, Hisui_Ginkgo_Barco_EventScript_Resident_Done
	msgbox Hisui_Ginkgo_Barco_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_HOUNDOOMINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_GINKGO_BARCO
Hisui_Ginkgo_Barco_EventScript_Resident_Done::
	msgbox Hisui_Ginkgo_Barco_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Ginkgo_Barco_EventScript_Resident_Text::
	.string "A CORPORAÇÃO GINKGO compra qualquer\n"
	.string "coisa. Isto aqui queimou o balcão.\p"
	.string "Leve de graça!$"

Hisui_Ginkgo_Barco_EventScript_Resident_After::
	.string "O VOLO queria esta pedra. Não diga que\n"
	.string "fui eu.$"

