FuchsiaCity_WardensHouse_Frlg_MapScripts::
	.byte 0

FuchsiaCity_WardensHouse_EventScript_Warden::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM04, FuchsiaCity_WardensHouse_EventScript_ExplainStrength
	goto_if_set FLAG_HIDE_SAFARI_ZONE_WEST_GOLD_TEETH, FuchsiaCity_WardensHouse_EventScript_GiveGoldTeeth
	msgbox FuchsiaCity_WardensHouse_Text_HifFuffHefifoo, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, FuchsiaCity_WardensHouse_EventScript_WardenYes
	call_if_eq VAR_RESULT, NO, FuchsiaCity_WardensHouse_EventScript_WardenNo
	release
	end

FuchsiaCity_WardensHouse_EventScript_GiveGoldTeeth::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_OBTAIN_TMHM
	message FuchsiaCity_WardensHouse_Text_GaveGoldTeethToWarden
	waitmessage
	waitfanfare
	msgbox FuchsiaCity_WardensHouse_Text_WardenPoppedInHisTeeth
	call EventScript_RestorePrevTextColor
	checkplayergender
	call_if_eq VAR_RESULT, MALE, FuchsiaCity_WardensHouse_EventScript_WardenThanksMale
	call_if_eq VAR_RESULT, FEMALE, FuchsiaCity_WardensHouse_EventScript_WardenThanksFemale
	giveitem_msg FuchsiaCity_WardensHouse_Text_ReceivedHM04FromWarden, ITEM_HM04
	setflag FLAG_GOT_HM04
	removeitem ITEM_GOLD_TEETH
	release
	end

FuchsiaCity_WardensHouse_EventScript_WardenThanksMale::
	msgbox FuchsiaCity_WardensHouse_Text_ThanksSonGiveYouSomething
	return

FuchsiaCity_WardensHouse_EventScript_WardenThanksFemale::
	msgbox FuchsiaCity_WardensHouse_Text_ThanksLassieGiveYouSomething
	return

FuchsiaCity_WardensHouse_EventScript_WardenYes::
	msgbox FuchsiaCity_WardensHouse_Text_AhHowheeHoHoo
	return

FuchsiaCity_WardensHouse_EventScript_WardenNo::
	msgbox FuchsiaCity_WardensHouse_Text_HeOhayHeHaHoo
	return

FuchsiaCity_WardensHouse_EventScript_ExplainStrength::
	msgbox FuchsiaCity_WardensHouse_Text_ExplainStrength
	release
	end

FuchsiaCity_WardensHouse_EventScript_DisplaySign1::
	msgbox FuchsiaCity_WardensHouse_Text_MonPhotosFossilsOnDisplay, MSGBOX_SIGN
	end

FuchsiaCity_WardensHouse_EventScript_DisplaySign2::
	msgbox FuchsiaCity_WardensHouse_Text_OldMonMerchandiseOnDisplay, MSGBOX_SIGN
	end

FuchsiaCity_WardensHouse_Text_HifFuffHefifoo::
	.string "GUARDA: Hif fuff hefifoo!\p"
	.string "Ha lof ha feef ee hafahi ho. Heff hee\n"
	.string "fwee!$"

FuchsiaCity_WardensHouse_Text_AhHowheeHoHoo::
	.string "Ah howhee ho hoo! Eef ee hafahi ho!$"

FuchsiaCity_WardensHouse_Text_HeOhayHeHaHoo::
	.string "Ha? He ohay heh ha hoo ee haheh!$"

FuchsiaCity_WardensHouse_Text_GaveGoldTeethToWarden::
	.string "{PLAYER} entregou GOLD TEETH ao\n"
	.string "GUARDA.$"

FuchsiaCity_WardensHouse_Text_WardenPoppedInHisTeeth::
	.string "O GUARDA encaixou os dentes na boca!$"

FuchsiaCity_WardensHouse_Text_ThanksSonGiveYouSomething::
	.string "GUARDA: Obrigado! Você salvou a minha\n"
	.string "vida!\p"
	.string "Ninguém entendia uma palavra do que eu\n"
	.string "dizia!\p"
	.string "Eu tinha vergonha até de aparecer no\n"
	.string "ESCRITÓRIO.\p"
	.string "Vou lhe dar uma coisa pelo trabalho que\n"
	.string "teve.$"

FuchsiaCity_WardensHouse_Text_ThanksLassieGiveYouSomething::
	.string "GUARDA: Obrigado! Você salvou a minha\n"
	.string "vida!\p"
	.string "Ninguém entendia uma palavra do que eu\n"
	.string "dizia!\p"
	.string "Eu tinha vergonha até de aparecer no\n"
	.string "ESCRITÓRIO.\p"
	.string "Vou lhe dar uma coisa pelo trabalho que\n"
	.string "teve.$"

FuchsiaCity_WardensHouse_Text_ReceivedHM04FromWarden::
	.string "{PLAYER} recebeu o HM04 do GUARDA.$"

FuchsiaCity_WardensHouse_Text_ExplainStrength::
	.string "GUARDA: O HM04 contém STRENGTH.\p"
	.string "Com ele, os POKéMON movem pedras fora\n"
	.string "de batalha.\p"
	.string "Ah, sim, você achou a CASA SECRETA da\n"
	.string "SAFARI ZONE?$"

@ Unused
FuchsiaCity_WardensHouse_Text_YouHaveTooMuchStuff::
	.string "なんや　にもつ\n"
	.string "いっぱいやんけ！$"

FuchsiaCity_WardensHouse_Text_MonPhotosFossilsOnDisplay::
	.string "Fotos e fósseis de POKéMON em\n"
	.string "exposição.$"

FuchsiaCity_WardensHouse_Text_OldMonMerchandiseOnDisplay::
	.string "Produtos antigos de POKéMON em\n"
	.string "exposição.$"

