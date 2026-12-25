MysteryGiftScript_MysticTicket::
	setvaddress MysteryGiftScript_MysticTicket
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_MYSTIC_TICKET, MysticTicket_Obtained
	vgoto_if_set FLAG_CAUGHT_LUGIA, MysticTicket_Obtained
	vgoto_if_set FLAG_CAUGHT_HO_OH, MysticTicket_Obtained
	checkitem ITEM_MYSTIC_TICKET
	vgoto_if_eq VAR_RESULT, TRUE, MysticTicket_Obtained
	vmessage sText_MysticTicketForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_MYSTIC_TICKET
	vgoto_if_eq VAR_RESULT, FALSE, MysticTicket_NoBagSpace
	giveitem ITEM_MYSTIC_TICKET
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	setflag FLAG_RECEIVED_MYSTIC_TICKET
	vmessage sText_MysticTicketUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

MysticTicket_NoBagSpace:
	vmessage sText_MysticTicketBagFull
	waitmessage
	waitbuttonpress
	release
	end

MysticTicket_Obtained:
	vmessage sText_MysticTicketThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_MysticTicketForYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Você deve ser {PLAYER}. Temos uma\n"
	.string "passagem para você.$"

sText_MysticTicketUseAtPort:
	.string "Parece ser para o porto de LILYCOVE\n"
	.string "CITY.\p"
	.string "Por que não vai lá ver do que se trata?$"

sText_MysticTicketThankYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.$"

sText_MysticTicketBagFull:
	.string "Oh, desculpe, {PLAYER}. O bolso\n"
	.string "ITENS-CHAVE da sua BOLSA está cheio.\p"
	.string "Guarde algo no seu PC e volte para\n"
	.string "pegar isto.$"
