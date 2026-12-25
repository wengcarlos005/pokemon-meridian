MysteryGiftScript_OldSeaMap::
	setvaddress MysteryGiftScript_OldSeaMap
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_OLD_SEA_MAP, OldSeaMap_Obtained
	vgoto_if_set FLAG_CAUGHT_MEW, OldSeaMap_Obtained
	checkitem ITEM_OLD_SEA_MAP
	vgoto_if_eq VAR_RESULT, TRUE, OldSeaMap_Obtained
	vmessage sText_MysteryGiftOldSeaMapForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_OLD_SEA_MAP
	vgoto_if_eq VAR_RESULT, FALSE, OldSeaMap_NoBagSpace
	giveitem ITEM_OLD_SEA_MAP
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	vmessage sText_MysteryGiftOldSeaMapUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_NoBagSpace:
	vmessage sText_MysteryGiftOldSeaMapBagFull
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_Obtained:
	vmessage sText_MysteryGiftOldSeaMapThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftOldSeaMapForYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Só confirmando: você é {PLAYER}?\p"
	.string "Recebemos este OLD SEA MAP endereçado\n"
	.string "a você.$"

sText_MysteryGiftOldSeaMapUseAtPort:
	.string "Parece ser para o porto de LILYCOVE\n"
	.string "CITY.\p"
	.string "Por que não vai lá ver do que se trata?$"

sText_MysteryGiftOldSeaMapThankYou:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.$"

sText_MysteryGiftOldSeaMapBagFull:
	.string "Oh, desculpe, {PLAYER}. O bolso\n"
	.string "ITENS-CHAVE da sua BOLSA está cheio.\p"
	.string "Guarde algo no seu PC e volte para\n"
	.string "pegar isto.$"
