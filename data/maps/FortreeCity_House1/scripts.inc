FortreeCity_House1_MapScripts::
	.byte 0

FortreeCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_FORTREE_NPC_TRADE_COMPLETED, FortreeCity_House1_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_PLUSLE, FortreeCity_House1_Text_YouWillTradeWontYou, FortreeCity_House1_EventScript_DeclineTrade, FortreeCity_House1_EventScript_NotRequestedMon, FortreeCity_House1_Text_MonYouTakeCare
	setflag FLAG_FORTREE_NPC_TRADE_COMPLETED
	release
	end

FortreeCity_House1_EventScript_DeclineTrade::
	msgbox FortreeCity_House1_Text_YouWontTradeMe, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox FortreeCity_House1_Text_ThisIsntAMon, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_TradeCompleted::
	msgbox FortreeCity_House1_Text_GoingToMakeVolbeatStrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_ExpertF::
	msgbox FortreeCity_House1_Text_TradingMemoriesWithOthers, MSGBOX_NPC
	end

FortreeCity_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House1_Text_YouWillTradeWontYou:
	.string "Uooooaaar! Eu preciso! Preciso de um\n"
	.string "{STR_VAR_1}! Faço qualquer coisa por\l"
	.string "ele!\p"
	.string "…Hã… Você ouviu? O meu grito do fundo\n"
	.string "do coração?\p"
	.string "Depois de ouvir isso, troca seu\n"
	.string "{STR_VAR_1} pelo meu {STR_VAR_2}, não\l"
	.string "troca?$"

FortreeCity_House1_Text_MonYouTakeCare:
	.string "Isso aí!\p"
	.string "{STR_VAR_1}, boas-vindas! {STR_VAR_2},\n"
	.string "cuide-se!$"

FortreeCity_House1_Text_ThisIsntAMon:
	.string "Hã, não, acho que não. Isso não é um\n"
	.string "{STR_VAR_1}.$"

FortreeCity_House1_Text_YouWontTradeMe:
	.string "Não? Não vai trocar? Nem depois de eu\n"
	.string "abrir o coração?$"

FortreeCity_House1_Text_GoingToMakeVolbeatStrong:
	.string "Daqui para a frente, vou deixar VOLBEAT\n"
	.string "superforte!\p"
	.string "Espero que faça o mesmo com PLUSLE!$"

FortreeCity_House1_Text_TradingMemoriesWithOthers:
	.string "Trocar POKéMON com os outros…\p"
	.string "É como trocar as próprias lembranças\n"
	.string "com outra pessoa.$"

FortreeCity_House1_Text_Zigzagoon:
	.string "ZIGZAGOON: Gumomoh?$"

