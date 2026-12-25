MauvilleCity_BikeShop_MapScripts::
	.byte 0

MauvilleCity_BikeShop_EventScript_Rydel::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BIKE, MauvilleCity_BikeShop_EventScript_AskSwitchBikes
	goto_if_set FLAG_DECLINED_BIKE, MauvilleCity_BikeShop_EventScript_SkipGreeting
	msgbox MauvilleCity_BikeShop_Text_RydelGreeting, MSGBOX_DEFAULT
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_SkipGreeting::
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_ChooseBike::
	message MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne
	waitmessage
	multichoice 21, 8, MULTI_BIKE, TRUE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_GetMachBike
	case 1, MauvilleCity_BikeShop_EventScript_GetAcroBike
	end

MauvilleCity_BikeShop_EventScript_NotFar::
	setflag FLAG_DECLINED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_YesFar::
	setflag FLAG_RECEIVED_BIKE
	goto MauvilleCity_BikeShop_EventScript_ChooseBike
	end

MauvilleCity_BikeShop_EventScript_GetMachBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseMachBike, MSGBOX_DEFAULT
	giveitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_GetAcroBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseAcroBike, MSGBOX_DEFAULT
	giveitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes, MSGBOX_DEFAULT
	special SwapRegisteredBike
	release
	end

MauvilleCity_BikeShop_EventScript_AskSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_WantToSwitchBikes, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_SwitchBikes
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_KeepBike
	end

@ If the player does not have a bike on them Rydel assumes its stored in the PC
MauvilleCity_BikeShop_EventScript_SwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_IllSwitchBikes, MSGBOX_DEFAULT
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchAcroForMach
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchMachForAcro
	msgbox MauvilleCity_BikeShop_Text_OhYourBikeIsInPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_KeepBike::
	msgbox MauvilleCity_BikeShop_Text_HappyYouLikeIt, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_SwitchAcroForMach::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedAcroForMach, MSGBOX_DEFAULT
	removeitem ITEM_ACRO_BIKE
	giveitem ITEM_MACH_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_SwitchMachForAcro::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedMachForAcro, MSGBOX_DEFAULT
	removeitem ITEM_MACH_BIKE
	giveitem ITEM_ACRO_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_Assistant::
	msgbox MauvilleCity_BikeShop_Text_HandbooksAreInBack, MSGBOX_NPC
	end

MauvilleCity_BikeShop_EventScript_MachBikeHandbook::
	message MauvilleCity_BikeShop_Text_MachHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage::
	multichoice 0, 0, MULTI_MACH_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_HowToRide
	case 1, MauvilleCity_BikeShop_EventScript_HowToTurn
	case 2, MauvilleCity_BikeShop_EventScript_SandySlopes
	case 3, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	end

MauvilleCity_BikeShop_EventScript_HowToRide::
	message MauvilleCity_BikeShop_Text_HowToRideMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_HowToTurn::
	message MauvilleCity_BikeShop_Text_HowToTurnMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_SandySlopes::
	message MauvilleCity_BikeShop_Text_SandySlopes
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitMachHandbook::
	release
	end

MauvilleCity_BikeShop_EventScript_AcroBikeHandbook::
	message MauvilleCity_BikeShop_Text_AcroHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage::
	multichoice 0, 0, MULTI_ACRO_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_Wheelies
	case 1, MauvilleCity_BikeShop_EventScript_BunnyHops
	case 2, MauvilleCity_BikeShop_EventScript_Jumps
	case 3, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	end

MauvilleCity_BikeShop_EventScript_Wheelies::
	message MauvilleCity_BikeShop_Text_Wheelies
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_BunnyHops::
	message MauvilleCity_BikeShop_Text_BunnyHops
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_Jumps::
	message MauvilleCity_BikeShop_Text_Jumps
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitAcroHandbook::
	release
	end

MauvilleCity_BikeShop_Text_RydelGreeting:
	.string "Ora, ora, o que temos aqui? Um cliente\n"
	.string "cheio de energia!\p"
	.string "Eu? Pode me chamar de RYDEL. Sou o dono\n"
	.string "desta loja.$"

MauvilleCity_BikeShop_Text_DidYouComeFromFarAway:
	.string "RYDEL: Seus TÊNIS DE CORRIDA… Estão\n"
	.string "imundos.\p"
	.string "Veio de muito longe?$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike:
	.string "RYDEL: É mesmo?\p"
	.string "Então acho que não precisa das minhas\n"
	.string "BICICLETAS.$"

MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne:
	.string "RYDEL: Hm, hm… … … … …\p"
	.string "Está dizendo que veio lá de\n"
	.string "LITTLEROOT?\p"
	.string "Minha nossa! É longe demais!\p"
	.string "Com uma BICICLETA minha, você iria a\n"
	.string "qualquer lugar, sentindo o carinho do\l"
	.string "vento!\p"
	.string "Já sei! Vou lhe dar uma BICICLETA!\p"
	.string "Ah, espere um pouco!\p"
	.string "Esqueci de dizer que há dois tipos!\p"
	.string "A MACH BIKE e a ACRO BIKE!\p"
	.string "A MACH BIKE é para quem quer sentir o\n"
	.string "vento no corpo!\p"
	.string "E a ACRO BIKE é para quem prefere\n"
	.string "manobras técnicas!\p"
	.string "Tenho coração mole, então fique com a\n"
	.string "que preferir!\p"
	.string "Qual você escolhe?$"

MauvilleCity_BikeShop_Text_ChoseMachBike:
	.string "{PLAYER} escolheu a MACH BIKE.$"

MauvilleCity_BikeShop_Text_ChoseAcroBike:
	.string "{PLAYER} escolheu a ACRO BIKE.$"

MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes:
	.string "RYDEL: Se der vontade de trocar de\n"
	.string "BICICLETA, é só vir me ver!$"

MauvilleCity_BikeShop_Text_WantToSwitchBikes:
	.string "RYDEL: Hein? Está pensando em trocar\n"
	.string "de BICICLETA?$"

MauvilleCity_BikeShop_Text_IllSwitchBikes:
	.string "RYDEL: Certo, sem problema! Eu troco\n"
	.string "para você!$"

MauvilleCity_BikeShop_Text_ExchangedMachForAcro:
	.string "{PLAYER} trocou a MACH BIKE por uma\n"
	.string "ACRO BIKE.$"

MauvilleCity_BikeShop_Text_ExchangedAcroForMach:
	.string "{PLAYER} trocou a ACRO BIKE por uma\n"
	.string "MACH BIKE.$"

MauvilleCity_BikeShop_Text_HappyYouLikeIt:
	.string "RYDEL: Bom, muito bom! Fico feliz que\n"
	.string "tenha gostado!$"

MauvilleCity_BikeShop_Text_OhYourBikeIsInPC:
	.string "Hein? Cadê a BICICLETA que eu lhe dei?\p"
	.string "Ah, entendi, você guardou no PC.\p"
	.string "Tire-a de lá, e eu troco com prazer!\p"
	.string "Que o vento esteja sempre a seu favor!$"

MauvilleCity_BikeShop_Text_HandbooksAreInBack:
	.string "Trabalho aqui e aprendo sobre\n"
	.string "BICICLETAS.\p"
	.string "Se quiser dicas de como pedalar, há uns\n"
	.string "manuais lá no fundo.$"

MauvilleCity_BikeShop_Text_MachHandbookWhichPage:
	.string "É um manual da MACH BIKE.\p"
	.string "Qual página quer ler?$"

MauvilleCity_BikeShop_Text_HowToRideMachBike:
	.string "A BICICLETA anda na direção em que\n"
	.string "você aperta o Direcional.\p"
	.string "Ela acelera conforme anda.\p"
	.string "Para parar, solte o Direcional. Ela vai\n"
	.string "freando até parar.\p"
	.string "Quer ler outra página?$"

MauvilleCity_BikeShop_Text_HowToTurnMachBike:
	.string "A MACH BIKE é veloz, mas demora a parar.\p"
	.string "Fazer curvas é meio complicado.\p"
	.string "Solte o Direcional um pouco antes da\n"
	.string "curva para reduzir.\p"
	.string "Quer ler outra página?$"

MauvilleCity_BikeShop_Text_SandySlopes:
	.string "Há pequenas ladeiras de areia por toda\n"
	.string "HOENN.\p"
	.string "A areia solta impede a subida normal.\p"
	.string "Mas, com a MACH BIKE, dá para subir num\n"
	.string "pulo.\p"
	.string "Quer ler outra página?$"

MauvilleCity_BikeShop_Text_AcroHandbookWhichPage:
	.string "É um manual da ACRO BIKE.\p"
	.string "Qual página quer ler?$"

MauvilleCity_BikeShop_Text_Wheelies:
	.string "Aperte o Botão B pedalando, e a roda da\n"
	.string "frente se levanta.\p"
	.string "Com o Direcional, dá para andar com ela\n"
	.string "erguida.\p"
	.string "Essa manobra se chama empinar.\p"
	.string "Quer ler outra página?$"

MauvilleCity_BikeShop_Text_BunnyHops:
	.string "Segurando o Botão B, a BICICLETA pula\n"
	.string "no lugar.\p"
	.string "Essa manobra se chama pulo de coelho.\p"
	.string "Também dá para andar pulando.\p"
	.string "Quer ler outra página?$"

MauvilleCity_BikeShop_Text_Jumps:
	.string "Aperte o Botão B e o Direcional juntos\n"
	.string "para saltar.\p"
	.string "Aperte para o lado para saltar de lado.\p"
	.string "Aperte para trás para virar no ar.\p"
	.string "Quer ler outra página?$"

