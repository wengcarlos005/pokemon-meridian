ProfileMan_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_SYS_CHAT_USED, ProfileMan_EventScript_GivenProfileBefore
	msgbox ProfileMan_Text_CollectTrainerProfiles, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_AskToSeeProfile::
	msgbox ProfileMan_Text_MayISeeYourProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateProfile
	case 1, ProfileMan_EventScript_DeclineShowProfile
	case 2, ProfileMan_EventScript_Info
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineShowProfile
	end

ProfileMan_EventScript_Info::
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_CreateProfile::
	msgbox ProfileMan_Text_LetsSeeItThen, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, 1, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_CancelShowProfile::
	msgbox ProfileMan_Text_NotIntoItRightNow, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_ShowProfile::
	setvar VAR_0x8004, 0
	special ShowEasyChatProfile
	waitmessage
	delay 80
	msgbox ProfileMan_Text_FantasticProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_DeclineShowProfile::
	msgbox ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_GivenProfileBefore::
	msgbox ProfileMan_Text_YouHaveWonderfulSmile, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_AskToSeeNewProfile::
	msgbox ProfileMan_Text_MayISeeYourNewProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateNewProfile
	case 1, ProfileMan_EventScript_DeclineNewProfile
	case 2, ProfileMan_EventScript_InfoNewProfile
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineNewProfile
	end

ProfileMan_EventScript_InfoNewProfile::
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_CreateNewProfile::
	msgbox ProfileMan_Text_EvenBetterThanLastProfile, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, 1, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_DeclineNewProfile::
	msgbox ProfileMan_Text_LikeProfileWayItIs, MSGBOX_DEFAULT
	release
	end

@ Unused
ProfileMan_EventScript_Ret::
	return

ProfileMan_Text_CollectTrainerProfiles:
	.string "Olá, TREINADOR! Que sorriso maravilhoso\n"
	.string "o seu.\p"
	.string "Tenho um hobby: colecionar perfis de\n"
	.string "TREINADORES POKéMON.$"

ProfileMan_Text_MayISeeYourProfile:
	.string "E então? Posso ver seu perfil?$"

ProfileMan_Text_EasyChatExplanation:
	.string "Você faz seu perfil juntando quatro\n"
	.string "palavras ou frases.\p"
	.string "Vou mostrar um exemplo com quatro\n"
	.string "textos.\p"
	.string "Dá para trocar esses quatro por outros\n"
	.string "como quiser e fazer o seu próprio\l"
	.string "perfil.\p"
	.string "Há muitos textos para usar.\p"
	.string "Eles ficam em grupos, como POKéMON,\n"
	.string "estilos de vida e hobbies, para\l"
	.string "facilitar.\p"
	.string "Primeiro escolha o grupo para ver a\n"
	.string "lista.\p"
	.string "Depois escolha a opção que quiser.\p"
	.string "Repita com os outros textos e pronto, é\n"
	.string "o seu perfil.$"

ProfileMan_Text_LetsSeeItThen:
	.string "Isso! Obrigado! Vamos ver, então.$"

ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile:
	.string "Oh, não, é mesmo?\p"
	.string "Imagino que alguém como você teria um\n"
	.string "perfil maravilhoso…$"

ProfileMan_Text_NotIntoItRightNow:
	.string "Oh? Não está a fim agora?\p"
	.string "Bem, por mim, qualquer hora serve!$"

ProfileMan_Text_YouHaveWonderfulSmile:
	.string "Olá, TREINADOR! Que sorriso maravilhoso\n"
	.string "o seu.$"

ProfileMan_Text_MayISeeYourNewProfile:
	.string "Posso ver seu novo perfil?$"

ProfileMan_Text_EvenBetterThanLastProfile:
	.string "Isso! Obrigado!\p"
	.string "Espero que seja ainda melhor do que o\n"
	.string "outro que você me mostrou.$"

ProfileMan_Text_LikeProfileWayItIs:
	.string "Oh, você gosta do seu perfil como está.\p"
	.string "Eu entendo: ele é maravilhoso do jeito\n"
	.string "que está.$"

ProfileMan_Text_FantasticProfile:
	.string "F-fantástico!\p"
	.string "Seu perfil é maravilhoso! Diz mesmo como\n"
	.string "você é.\p"
	.string "Quem ouvir este perfil vai se encantar\n"
	.string "com você!\p"
	.string "Obrigado!$"

@ Unused
ProfileMan_Text_YouKnowSecretSaying:
	.string "Oh? Você conhece a frase secreta!\p"
	.string "Então agora você também faz parte do\n"
	.string "CLUBE DE EVENTOS MISTERIOSOS!$"
