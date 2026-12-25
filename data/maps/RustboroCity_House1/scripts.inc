RustboroCity_House1_MapScripts::
	.byte 0

RustboroCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_NPC_TRADE_COMPLETED, RustboroCity_House1_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_SEEDOT, RustboroCity_House1_Text_IllTradeIfYouWant, RustboroCity_House1_EventScript_DeclineTrade, RustboroCity_House1_EventScript_NotRequestedMon, RustboroCity_House1_Text_PleaseBeGoodToMyPokemon
	setflag FLAG_RUSTBORO_NPC_TRADE_COMPLETED
	release
	end

RustboroCity_House1_EventScript_DeclineTrade::
	msgbox RustboroCity_House1_Text_YouDontWantToThatsOkay, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox RustboroCity_House1_Text_DoesntLookLikeMonToMe, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_TradeCompleted::
	msgbox RustboroCity_House1_Text_AnyPokemonCanBeCute, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_Hiker::
	msgbox RustboroCity_House1_Text_AllSortsOfPlaces, MSGBOX_NPC
	end

RustboroCity_House1_Text_IllTradeIfYouWant:
	.string "Hein? Meu POKéMON é fofo? Claro, eu já\n"
	.string "sabia.\p"
	.string "Mas, se você quer mesmo, aceito trocar.\p"
	.string "Troco meu {STR_VAR_2} por um\n"
	.string "{STR_VAR_1}, se quiser.$"

RustboroCity_House1_Text_PleaseBeGoodToMyPokemon:
	.string "Eheheh… Trate bem o meu POKéMON.$"

RustboroCity_House1_Text_DoesntLookLikeMonToMe:
	.string "Hein? Isso não se parece nada com um\n"
	.string "{STR_VAR_1}.$"

RustboroCity_House1_Text_YouDontWantToThatsOkay:
	.string "Ah, se não quiser, tudo bem. Mas meu\n"
	.string "POKéMON é fofo, sabe…$"

RustboroCity_House1_Text_AnyPokemonCanBeCute:
	.string "Qualquer POKéMON fica fofo se for\n"
	.string "criado com carinho.$"

RustboroCity_House1_Text_AllSortsOfPlaces:
	.string "Em todo tipo de lugar há todo tipo de\n"
	.string "POKéMON e de gente.\p"
	.string "Acho fascinante, por isso viajo para\n"
	.string "todo lado.$"

