.equ GAVE_PROFILE,  VAR_TEMP_1

MysteryEventClub_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq GAVE_PROFILE, TRUE, EventScript_AlreadyGaveProfile
	goto_if_set FLAG_SYS_SET_TRAINER_CARD_PROFILE, EventScript_GivenProfileBefore
	msgbox Text_IdLoveToHearYourProfile
	goto EventScript_AskForProfile
	end

EventScript_AlreadyGaveProfile:
	msgbox Text_TellMoreNextTime
	release
	end

EventScript_AskForProfile:
	message Text_TellMeWhatsYourProfile
	waitmessage
	multichoice 18, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, EventScript_AcceptGiveProfile
	case 1, EventScript_DeclineGiveProfile
	case 2, EventScript_ProfileInfo
	case MULTI_B_PRESSED, EventScript_DeclineGiveProfile
	end

EventScript_ProfileInfo:
	msgbox Text_ExplainProfile
	goto EventScript_AskForProfile
	end

EventScript_AcceptGiveProfile:
	msgbox Text_WhatsYourProfile
	closemessage
	goto EventScript_GiveProfile
	end

EventScript_CancelGiveProfile:
	msgbox Text_DecidedNotTo
	release
	end

EventScript_GaveProfile:
	setvar GAVE_PROFILE, TRUE
	setvar VAR_0x8004, 0
	special ShowEasyChatProfile
	waitmessage
	delay 80
	msgbox Text_ProfileSaysSomethingAboutYou
	release
	end

EventScript_DeclineGiveProfile:
	msgbox Text_DontBeLikeThat
	release
	end

EventScript_GivenProfileBefore:
	msgbox Text_HiWeMeetAgain
	goto EventScript_AskForNewProfile
	end

EventScript_AskForNewProfile:
	message Text_ChangeYourProfile
	waitmessage
	multichoice 18, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, EventScript_AcceptGiveNewProfile
	case 1, EventScript_DeclineGiveNewProfile
	case 2, EventScript_ProfileInfo2
	@case MULTI_B_PRESSED, EventScript_DeclineGiveNewProfile
	end

EventScript_ProfileInfo2:
	msgbox Text_ExplainProfile
	goto EventScript_AskForNewProfile
	end

EventScript_AcceptGiveNewProfile:
	msgbox Text_WhatAreYouLikeNow
	closemessage
	goto EventScript_GiveProfile
	end

EventScript_DeclineGiveNewProfile:
	msgbox Text_LikeProfileWayItIs
	release
	end

EventScript_GaveSpecialProfile:
	setvar GAVE_PROFILE, TRUE
	setvar VAR_0x8004, 0
	special ShowEasyChatProfile
	waitmessage
	delay 80
	msgbox Text_HeardThatBefore
	release
	end

EventScript_GiveProfile:
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_0x8004, 0, EventScript_GaveSpecialProfile
	goto_if_eq VAR_RESULT, FALSE, EventScript_CancelGiveProfile
	goto_if_eq VAR_RESULT, TRUE, EventScript_GaveProfile
	end

Text_IdLoveToHearYourProfile:
	.string "Oi, prazer em conhecer!\p"
	.string "…Que frieza. Não vai dizer oi também?\p"
	.string "Vamos, me conte sobre você.\p"
	.string "Eu adoraria ouvir seu perfil!$"

Text_TellMeWhatsYourProfile:
	.string "Conte algo de bom sobre você. Qual é o\n"
	.string "seu perfil?$"

Text_ExplainProfile:
	.string "Um perfil é escrito com quatro palavras\n"
	.string "ou frases.\p"
	.string "Há muitas palavras para escolher.\p"
	.string "Elas ficam em vários grupos práticos.\p"
	.string "Primeiro escolha um grupo, depois uma\n"
	.string "palavra ou frase.\p"
	.string "…É mais fácil do que parece. Por que não\n"
	.string "tenta?$"

Text_WhatsYourProfile:
	.string "Qual é o seu perfil?$"

Text_DontBeLikeThat:
	.string "Aaah… Não faça assim. Pode me contar\n"
	.string "seu perfil.$"

Text_DecidedNotTo:
	.string "Oh, decidiu não fazer? Que coisa mais\n"
	.string "volúvel, hein?$"

Text_HiWeMeetAgain:
	.string "Oi! Nos encontramos de novo!$"

Text_ChangeYourProfile:
	.string "Quer mudar seu perfil?$"

Text_WhatAreYouLikeNow:
	.string "Como você é agora? Eu queria muito\n"
	.string "saber.$"

Text_LikeProfileWayItIs:
	.string "Certo, você gosta do seu perfil como\n"
	.string "está.\p"
	.string "Eu também acho bom.$"

Text_ProfileSaysSomethingAboutYou:
	.string "Hmhm…\p"
	.string "Seu perfil diz muito sobre quem você é.\p"
	.string "Agora que conheço você melhor, nossa\n"
	.string "amizade ficou ainda maior!$"

Text_HeardThatBefore:
	.string "Oh, já ouvi isso antes…\p"
	.string "Acho que meu primo, que mora longe,\n"
	.string "sempre dizia isso.$"

Text_TellMoreNextTime:
	.string "Da próxima vez, conte mais sobre você!$"
