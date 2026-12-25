VermilionCity_House1_Frlg_MapScripts::
	.byte 0

VermilionCity_House1_EventScript_FishingGuru::
	lock
	faceplayer
	goto_if_set FLAG_GOT_OLD_ROD, VermilionCity_House1_EventScript_AlreadyGotOldRod
	msgbox VermilionCity_House1_Text_ImFishingGuruDoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VermilionCity_House1_EventScript_GiveOldRod
	msgbox VermilionCity_House1_Text_OhThatsSoDisappointing
	release
	end

VermilionCity_House1_EventScript_AlreadyGotOldRod::
	msgbox VermilionCity_House1_Text_HowAreTheFishBiting
	release
	end

VermilionCity_House1_EventScript_GiveOldRod::
	checkitemspace ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_House1_EventScript_NoRoomForOldRod
	additem ITEM_OLD_ROD
	msgbox VermilionCity_House1_Text_TakeThisAndFish
	msgreceiveditem VermilionCity_House1_Text_ReceivedOldRodFromFishingGuru, ITEM_OLD_ROD
	setflag FLAG_GOT_OLD_ROD
	msgbox VermilionCity_House1_Text_FishingIsAWayOfLife
	release
	end

VermilionCity_House1_EventScript_NoRoomForOldRod::
	msgbox VermilionCity_House1_Text_NoRoomForNiceGift
	release
	end

VermilionCity_House1_Text_ImFishingGuruDoYouLikeToFish::
	.string "Eu sou o GURU DA PESCA!\p"
	.string "Eu simplesmente aaamo pescar! Não vivo\n"
	.string "sem isso.\p"
	.string "Diga, você gosta de pescar?$"

VermilionCity_House1_Text_TakeThisAndFish::
	.string "Esplêndido! Gostei do seu estilo. Acho\n"
	.string "que vamos ser amigos.\p"
	.string "Tome isto e vá pescar!$"

VermilionCity_House1_Text_ReceivedOldRodFromFishingGuru::
	.string "{PLAYER} recebeu uma OLD ROD do GURU DA\n"
	.string "PESCA.$"

VermilionCity_House1_Text_FishingIsAWayOfLife::
	.string "Pescar é um modo de vida! É como a mais\n"
	.string "fina poesia.\p"
	.string "Do mar aos rios, vá atrás do peixe dos\n"
	.string "seus sonhos.$"

VermilionCity_House1_Text_OhThatsSoDisappointing::
	.string "Ah… Que decepção…$"

VermilionCity_House1_Text_HowAreTheFishBiting::
	.string "Olá, {PLAYER}!\p"
	.string "Os peixes estão mordendo a isca?$"

VermilionCity_House1_Text_NoRoomForNiceGift::
	.string "Ah, não!\p"
	.string "Eu tinha um belo presente, mas você não\n"
	.string "tem espaço!$"

