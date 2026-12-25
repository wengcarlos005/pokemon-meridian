Unova_Castelia_Torre_MapScripts::
	.byte 0

Unova_Castelia_Torre_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_CASTELIA_TORRE, Unova_Castelia_Torre_EventScript_Resident_Done
	msgbox Unova_Castelia_Torre_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_PRISM_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_CASTELIA_TORRE
Unova_Castelia_Torre_EventScript_Resident_Done::
	msgbox Unova_Castelia_Torre_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_Torre_EventScript_Resident_Text::
	.string "Cinquenta e cinco andares e ninguém me\n"
	.string "traz um café.\p"
	.string "Você trouxe conversa! Leve isto.$"

Unova_Castelia_Torre_EventScript_Resident_After::
	.string "O elevador sobe tão rápido que o ouvido\n"
	.string "estala.$"

