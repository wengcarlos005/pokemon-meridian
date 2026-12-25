MysteryGiftScript_AuroraTicket::
	setvaddress MysteryGiftScript_AuroraTicket
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_AURORA_TICKET, AuroraTicket_Obtained
	vgoto_if_set FLAG_BATTLED_DEOXYS, AuroraTicket_Obtained
	checkitem ITEM_AURORA_TICKET
	vgoto_if_eq VAR_RESULT, TRUE, AuroraTicket_Obtained
	vmessage sText_AuroraTicketForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_AURORA_TICKET
	vgoto_if_eq VAR_RESULT, FALSE, AuroraTicket_NoBagSpace
	giveitem ITEM_AURORA_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_RECEIVED_AURORA_TICKET
	vmessage sText_AuroraTicketUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_NoBagSpace:
	vmessage sText_AuroraTicketBagFull
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_Obtained:
	vmessage sText_AuroraTicketThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_AuroraTicketForYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Você deve ser {PLAYER}. Temos uma\n"
	.string "passagem para você.$"

sText_AuroraTicketUseAtPort:
	.string "Parece ser para o porto de LILYCOVE\n"
	.string "CITY.\p"
	.string "Por que não vai lá ver do que se trata?$"

sText_AuroraTicketThankYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.$"

sText_AuroraTicketBagFull:
	.string "Oh, desculpe, {PLAYER}. O bolso\n"
	.string "ITENS-CHAVE da sua BOLSA está cheio.\p"
	.string "Guarde algo no seu PC e volte para\n"
	.string "pegar isto.$"
