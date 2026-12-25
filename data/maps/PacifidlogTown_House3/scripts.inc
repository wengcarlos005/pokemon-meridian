PacifidlogTown_House3_MapScripts::
	.byte 0

PacifidlogTown_House3_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED, PacifidlogTown_House3_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_HORSEA, PacifidlogTown_House3_Text_WillingToTradeIt, PacifidlogTown_House3_EventScript_DeclineTrade, PacifidlogTown_House3_EventScript_NotRequestedMon, PacifidlogTown_House3_Text_ItsSubtlyDifferentThankYou
	setflag FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED
	release
	end

PacifidlogTown_House3_EventScript_DeclineTrade::
	msgbox PacifidlogTown_House3_Text_NotDesperateOrAnything, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox PacifidlogTown_House3_Text_WontAcceptAnyLessThanRealMon, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_TradeCompleted::
	msgbox PacifidlogTown_House3_Text_ReallyWantedToGetBagon, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_Girl::
	msgbox PacifidlogTown_House3_Text_IsThatAPokedex, MSGBOX_NPC
	end

PacifidlogTown_House3_Text_WillingToTradeIt:
	.string "Veja este {STR_VAR_2}!\p"
	.string "É o {STR_VAR_2} que peguei ontem para\n"
	.string "comemorar meu aniversário!\p"
	.string "Ah, vejo que você quer! Afinal, não tem\n"
	.string "preço!\p"
	.string "Vamos fazer assim: talvez eu troque por\n"
	.string "um {STR_VAR_1}.$"

PacifidlogTown_House3_Text_ItsSubtlyDifferentThankYou:
	.string "Ah, então isto é um {STR_VAR_1}?\p"
	.string "Parece um {STR_VAR_2}, mas é sutilmente\n"
	.string "diferente.\p"
	.string "Obrigada!$"

PacifidlogTown_House3_Text_WontAcceptAnyLessThanRealMon:
	.string "Não, não, não! Só aceito um {STR_VAR_1}\n"
	.string "de verdade!$"

PacifidlogTown_House3_Text_NotDesperateOrAnything:
	.string "Ah, então não vai trocar?\p"
	.string "Tudo bem. Também não estou com tanta\n"
	.string "pressa.$"

PacifidlogTown_House3_Text_ReallyWantedToGetBagon:
	.string "Sei que eu podia procurar um por conta\n"
	.string "própria, mas…\p"
	.string "Eu queria muito um BAGON pego por outro\n"
	.string "TREINADOR…$"

PacifidlogTown_House3_Text_IsThatAPokedex:
	.string "Isso é uma POKéDEX?\p"
	.string "Você encontrou muitos POKéMON\n"
	.string "diferentes?\p"
	.string "Queria ser como você.$"

