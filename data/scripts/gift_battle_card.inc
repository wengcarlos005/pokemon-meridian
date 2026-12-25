MysteryGiftScript_BattleCard::
	setvaddress MysteryGiftScript_BattleCard
	vgoto_if_set FLAG_MYSTERY_GIFT_DONE, MysteryGiftScript_BattleCardInfo
	setorcopyvar VAR_RESULT, GET_CARD_BATTLES_WON
	specialvar VAR_0x8008, GetMysteryGiftCardStat
	vgoto_if_ne VAR_0x8008, REQUIRED_CARD_BATTLES, MysteryGiftScript_BattleCardInfo
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard_WonPrize
	waitmessage
	waitbuttonpress
	giveitem ITEM_POTION
	release
	setflag FLAG_MYSTERY_GIFT_DONE
	end

MysteryGiftScript_BattleCardInfo:
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftBattleCountCard:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Seu BATTLE COUNT CARD registra suas\n"
	.string "batalhas contra TREINADORES com o\l"
	.string "mesmo CARD.\p"
	.string "Procure TREINADORES com o mesmo CARD e\n"
	.string "batalhe com eles.\p"
	.string "Veja o ranking geral lendo as NEWS.\p"
	.string "Experimente!$"

sText_MysteryGiftBattleCountCard_WonPrize:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Parabéns!\p"
	.string "Você ganhou um prêmio por vencer três\n"
	.string "batalhas!\p"
	.string "Esperamos que isso anime você a\n"
	.string "batalhar mais.$"
