CeruleanCity_BikeShop_Frlg_MapScripts::
	.byte 0

CeruleanCity_BikeShop_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BICYCLE, CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle
	goto_if_set FLAG_GOT_BIKE_VOUCHER, CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher
	showmoneybox 0, 0
	message CeruleanCity_BikeShop_Text_WelcomeToBikeShop
	waitmessage
	multichoice 11, 0, MULTI_BIKE_SHOP, FALSE
	hidemoneybox
	showmoneybox 0, 0
	switch VAR_RESULT
	case 0, CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle
	case 1, CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	case 127, CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

@ The Bicycle price / players money is never actually checked
CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle::
	msgbox CeruleanCity_BikeShop_Text_SorryYouCantAffordIt
	goto CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

CeruleanCity_BikeShop_EventScript_ClerkGoodbye::
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain
	hidemoneybox
	release
	end

CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher::
	msgbox CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo
	msgreceiveditem CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle, ITEM_BICYCLE, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	removeitem ITEM_BIKE_VOUCHER
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain
	release
	end

CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle::
	msgbox CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle
	release
	end

@ Unused
CeruleanCity_BikeShop_EventScript_NoRoomForBicycle::
	msgbox CeruleanCity_BikeShop_Text_MakeRoomForBicycle
	release
	end

CeruleanCity_BikeShop_EventScript_Woman::
	msgbox CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe, MSGBOX_NPC
	end

CeruleanCity_BikeShop_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BICYCLE, CeruleanCity_BikeShop_EventScript_YoungsterHaveBike
	msgbox CeruleanCity_BikeShop_Text_BikesCoolButExpensive
	release
	end

CeruleanCity_BikeShop_EventScript_YoungsterHaveBike::
	msgbox CeruleanCity_BikeShop_Text_WowYourBikeIsCool
	release
	end

CeruleanCity_BikeShop_EventScript_Bicycle::
	msgbox CeruleanCity_BikeShop_Text_ShinyNewBicycle, MSGBOX_SIGN
	end

CeruleanCity_BikeShop_Text_WelcomeToBikeShop::
	.string "Oi! Boas-vindas à nossa LOJA DE\n"
	.string "BICICLETAS.\p"
	.string "Temos a BICICLETA perfeita para você!$"

CeruleanCity_BikeShop_Text_SorryYouCantAffordIt::
	.string "Sinto muito! O seu dinheiro não dá!$"

CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo::
	.string "Ah, isso é…\p"
	.string "Um BIKE VOUCHER!\p"
	.string "Certo! Aqui está!$"

CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle::
	.string "{PLAYER} trocou o BIKE VOUCHER por uma\n"
	.string "BICYCLE.$"

CeruleanCity_BikeShop_Text_ThankYouComeAgain::
	.string "Agradeço! Volte sempre!$"

CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle::
	.string "Gostou da BICICLETA nova? Está\n"
	.string "andando bem?\p"
	.string "Dá para usar na CYCLING ROAD e até em\n"
	.string "cavernas!$"

CeruleanCity_BikeShop_Text_MakeRoomForBicycle::
	.string "Melhor abrir espaço para a sua\n"
	.string "BICICLETA!$"

CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe::
	.string "Para mim, uma bicicleta comum já está\n"
	.string "ótimo.\p"
	.string "Afinal, não dá para pôr cestinha em uma\n"
	.string "mountain bike.$"

CeruleanCity_BikeShop_Text_BikesCoolButExpensive::
	.string "Estas bicicletas são legais, mas são\n"
	.string "caras demais!$"

CeruleanCity_BikeShop_Text_WowYourBikeIsCool::
	.string "Uau. A sua BICICLETA é muito legal!$"

@ Unused
CeruleanCity_BikeShop_Text_GermanFoldableBicyleFinallyOnMarket::
	.string "ついに　はつばい！\p"
	.string "ドイツ　せい　さいこうきゅう\n"
	.string "おりたたみ　じてんしゃ！$"

CeruleanCity_BikeShop_Text_ShinyNewBicycle::
	.string "Uma BICICLETA novinha em folha!$"

