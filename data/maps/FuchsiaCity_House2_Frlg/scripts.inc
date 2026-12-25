FuchsiaCity_House2_Frlg_MapScripts::
	.byte 0

FuchsiaCity_House2_EventScript_FishingGurusBrother::
	lock
	faceplayer
	goto_if_set FLAG_GOT_GOOD_ROD, FuchsiaCity_House2_EventScript_AlreadyGotGoodRod
	msgbox FuchsiaCity_House2_Text_DoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_House2_EventScript_GiveGoodRod
	msgbox FuchsiaCity_House2_Text_OhThatsDisappointing
	release
	end

FuchsiaCity_House2_EventScript_AlreadyGotGoodRod::
	msgbox FuchsiaCity_House2_Text_HowAreTheFishBiting
	release
	end

FuchsiaCity_House2_EventScript_GiveGoodRod::
	msgbox FuchsiaCity_House2_Text_LikeYourStyleTakeThis
	checkitemspace ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	giveitem_msg FuchsiaCity_House2_Text_ReceivedGoodRod, ITEM_GOOD_ROD
	msgbox FuchsiaCity_House2_Text_GoodRodCanCatchBetterMons
	setflag FLAG_GOT_GOOD_ROD
	release
	end

FuchsiaCity_House2_EventScript_NoRoomForGoodRod::
	msgbox FuchsiaCity_House2_Text_YouHaveNoRoomForGift
	release
	end

FuchsiaCity_House2_Text_DoYouLikeToFish::
	.string "Sou o irmão mais velho do GURU DA PESCA.\p"
	.string "Eu simplesmente aaamo pescar! Não vivo\n"
	.string "sem isso.\p"
	.string "Me diga, você gosta de pescar?$"

FuchsiaCity_House2_Text_LikeYourStyleTakeThis::
	.string "Ótimo! Gostei do seu estilo. Acho que\n"
	.string "podemos ser amigos.\p"
	.string "Tome isto e vá pescar!$"

FuchsiaCity_House2_Text_ReceivedGoodRod::
	.string "{PLAYER} recebeu uma GOOD ROD do irmão\n"
	.string "do GURU DA PESCA.$"

FuchsiaCity_House2_Text_GoodRodCanCatchBetterMons::
	.string "Pescar é um modo de vida! É como a mais\n"
	.string "fina poesia.\p"
	.string "Uma OLD ROD só pega MAGIKARP, não é?\p"
	.string "Mas com uma GOOD ROD dá para pegar\n"
	.string "POKéMON bem melhores.$"

FuchsiaCity_House2_Text_OhThatsDisappointing::
	.string "Ah… Que decepção…$"

FuchsiaCity_House2_Text_HowAreTheFishBiting::
	.string "Olá, {PLAYER}!\p"
	.string "Os peixes estão mordendo?$"

FuchsiaCity_House2_Text_YouHaveNoRoomForGift::
	.string "Ah, não!\p"
	.string "Eu tinha um presente para você, mas\n"
	.string "falta espaço!$"

