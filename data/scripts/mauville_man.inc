MauvilleCity_PokemonCenter_1F_EventScript_MauvilleOldMan::
	special Script_GetCurrentMauvilleMan
	switch VAR_RESULT
	case MAUVILLE_MAN_BARD, MauvilleCity_PokemonCenter_1F_EventScript_Bard
	case MAUVILLE_MAN_HIPSTER, MauvilleCity_PokemonCenter_1F_EventScript_Hipster
	case MAUVILLE_MAN_TRADER, MauvilleCity_PokemonCenter_1F_EventScript_Trader
	case MAUVILLE_MAN_STORYTELLER, MauvilleCity_PokemonCenter_1F_EventScript_Storyteller
	case MAUVILLE_MAN_GIDDY, MauvilleCity_PokemonCenter_1F_EventScript_Giddy
	end

@ Bard
MauvilleCity_PokemonCenter_1F_EventScript_Bard::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToHearMySong, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_PlaySong
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineSong
	end

MauvilleCity_PokemonCenter_1F_EventScript_PlaySong::
	setvar VAR_0x8004, FALSE  @ Play his current song
	special PlayBardSong
	delay 60
	special HasBardSongBeenChanged
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_AskToWriteLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_WishICouldPlaySongForOthers, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineSong::
	msgbox MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues1, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_AskToWriteLyrics::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToWriteSomeLyrics, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics
	end

MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics::
	setvar VAR_0x8004, EASY_CHAT_TYPE_BARD_SONG
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_LetMeSingItForYou, MSGBOX_DEFAULT
	setvar VAR_0x8004, TRUE  @ Play the new song
	special PlayBardSong
	delay 60
	msgbox MauvilleCity_PokemonCenter_1F_Text_ThatHowYouWantedSongToGo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics
	special SaveBardSongLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_IllSingThisSongForAWhile, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics::
	msgbox MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues2, MSGBOX_DEFAULT
	release
	end

@ Hipster
MauvilleCity_PokemonCenter_1F_EventScript_Hipster::
	lock
	faceplayer
	setflag FLAG_UNLOCKED_TRENDY_SAYINGS
	msgbox MauvilleCity_PokemonCenter_1F_Text_TeachWhatsHipAndHappening, MSGBOX_DEFAULT
	special HasHipsterTaughtWord
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_TryTeachWord
	msgbox MauvilleCity_PokemonCenter_1F_Text_IAlreadyTaughtYou, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTeachWord::
	special HipsterTryTeachWord
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_TeachWord
	msgbox MauvilleCity_PokemonCenter_1F_Text_IveGotNothingNewToTeach, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TeachWord::
	msgbox MauvilleCity_PokemonCenter_1F_Text_HaveYouHeardOfWord, MSGBOX_DEFAULT
	special SetHipsterTaughtWord
	release
	end

@ Trader
MauvilleCity_PokemonCenter_1F_Text_WantToTradeDecor:
	.string "Oi, eu sou o TROCADOR. Quer trocar\n"
	.string "enfeites comigo?$"

MauvilleCity_PokemonCenter_1F_Text_TraderFeelingTheBlues:
	.string "Oh… Agora fiquei triste…$"

MauvilleCity_PokemonCenter_1F_Text_WeveAlreadyTraded:
	.string "Mas nós dois já trocamos enfeites.$"

MauvilleCity_PokemonCenter_1F_Text_PickADecorItem:
	.string "Se vir algum enfeite meu que queira, é\n"
	.string "só falar.$"

MauvilleCity_PokemonCenter_1F_Text_YouDontWantAnything:
	.string "Não quer nada? Eu me sinto rejeitado…$"

MauvilleCity_PokemonCenter_1F_Text_OnceBelongedToPlayerDoYouWantIt:
	.string "Esse enfeite já foi de {STR_VAR_1}.\p"
	.string "Você quer?$"

MauvilleCity_PokemonCenter_1F_Text_YouDontHaveAnyDecor:
	.string "Ei… Espere um pouco. Você não tem\n"
	.string "nenhum enfeite!$"

MauvilleCity_PokemonCenter_1F_Text_PickTheDecorToTrade:
	.string "Certo, escolha o enfeite que vai me dar\n"
	.string "em troca.$"

MauvilleCity_PokemonCenter_1F_Text_YouDontWantToTrade:
	.string "Não vai trocar comigo? Eu me sinto\n"
	.string "rejeitado…$"

MauvilleCity_PokemonCenter_1F_Text_YouveNoRoomForThis:
	.string "Você já tem o máximo de {STR_VAR_2}. Não\n"
	.string "cabe mais.$"

MauvilleCity_PokemonCenter_1F_Text_SoWellTradeTheseDecor:
	.string "Certo, então trocamos meu {STR_VAR_3}\n"
	.string "pelo seu {STR_VAR_2}?$"

MauvilleCity_PokemonCenter_1F_Text_ThatDecorIsInUse:
	.string "Esse enfeite está em uso. Não dá para\n"
	.string "trocar.$"

MauvilleCity_PokemonCenter_1F_Text_SendDecorToYourPC:
	.string "Então está trocado! Vou mandar meu\n"
	.string "enfeite para o seu PC.$"

MauvilleCity_PokemonCenter_1F_Text_CantTradeThatOne:
	.string "Ops! Desculpe! Esse enfeite é\n"
	.string "raríssimo. Não posso trocar!\p"
	.string "Que tal outra coisa?$"

MauvilleCity_PokemonCenter_1F_EventScript_Trader::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_WantToTradeDecor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineTrade
	special GetTraderTradedFlag
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_AlreadyTraded
	message MauvilleCity_PokemonCenter_1F_Text_PickADecorItem
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineTrade::
	msgbox MauvilleCity_PokemonCenter_1F_Text_TraderFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_AlreadyTraded::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WeveAlreadyTraded, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive::
	special TraderMenuGetDecoration
	goto_if_eq VAR_0x8004, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelPickDecor
	goto_if_eq VAR_0x8004, 0xFFFF, MauvilleCity_PokemonCenter_1F_EventScript_InvalidDecor
	msgbox MauvilleCity_PokemonCenter_1F_Text_OnceBelongedToPlayerDoYouWantIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_PickDifferentDecor
	special DoesPlayerHaveNoDecorations
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_DontHaveAnyDecor
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	end

MauvilleCity_PokemonCenter_1F_EventScript_CancelPickDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontWantAnything, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_InvalidDecor::
	message MauvilleCity_PokemonCenter_1F_Text_CantTradeThatOne
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDifferentDecor::
	message MauvilleCity_PokemonCenter_1F_Text_PickADecorItem
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_DontHaveAnyDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontHaveAnyDecor, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive::
	msgbox MauvilleCity_PokemonCenter_1F_Text_PickTheDecorToTrade, MSGBOX_DEFAULT
	special TraderShowDecorationMenu
	goto_if_eq VAR_0x8006, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelGiveDecor
	goto_if_eq VAR_0x8006, 0xFFFF, MauvilleCity_PokemonCenter_1F_EventScript_DecorInUse
	special IsDecorationCategoryFull
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_NoRoomForDecor
	msgbox MauvilleCity_PokemonCenter_1F_Text_SoWellTradeTheseDecor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	special TraderDoDecorationTrade
	msgbox MauvilleCity_PokemonCenter_1F_Text_SendDecorToYourPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_CancelGiveDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontWantToTrade, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DecorInUse::
	msgbox MauvilleCity_PokemonCenter_1F_Text_ThatDecorIsInUse, MSGBOX_DEFAULT
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	end

MauvilleCity_PokemonCenter_1F_EventScript_NoRoomForDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouveNoRoomForThis, MSGBOX_DEFAULT
	release
	end

@ Storyteller
MauvilleCity_PokemonCenter_1F_Text_WillYouHearMyTale:
	.string "Eu sou o CONTADOR DE HISTÓRIAS. Conto\n"
	.string "lendas de grandes TREINADORES.\p"
	.string "Quer ouvir uma história?$"

MauvilleCity_PokemonCenter_1F_Text_StorytellerFeelingTheBlues:
	.string "Oh… Agora fiquei triste…$"

MauvilleCity_PokemonCenter_1F_Text_WhichTaleToTell:
	.string "Conheço estas lendas. Qual história\n"
	.string "quer que eu conte?$"

MauvilleCity_PokemonCenter_1F_Text_IKnowNoTales:
	.string "Mas não conheço nenhum TREINADOR\n"
	.string "lendário. Logo, não sei história\l"
	.string "nenhuma.\p"
	.string "Onde se acha um TREINADOR digno de uma\n"
	.string "lenda?$"

MauvilleCity_PokemonCenter_1F_Text_YouDidStatXTimes:
	.string "O quê?! Você… Você…\p"
	.string "{STR_VAR_2}: {STR_VAR_1}?!\p"
	.string "É mesmo magnífico! É o nascimento de\n"
	.string "uma nova lenda!$"

MauvilleCity_PokemonCenter_1F_Text_CouldThereBeOtherLegends:
	.string "Isso me faz pensar: haverá outros\n"
	.string "TREINADORES com lendas ainda maiores à\l"
	.string "espera?$"

MauvilleCity_PokemonCenter_1F_Text_HaveYouAnyLegendaryTales:
	.string "Você é TREINADOR?\p"
	.string "Então me diga: tem alguma história que\n"
	.string "seja ao menos um pouco lendária?$"

@ Unused
MauvilleCity_PokemonCenter_1F_Text_HearAnotherLegendaryTale:
	.string "A propósito… Quer ouvir outra lenda?$"

MauvilleCity_PokemonCenter_1F_Text_NotWorthyOfLegend:
	.string "Hmm… Não estou satisfeito…\p"
	.string "Queria que você me trouxesse algo digno\n"
	.string "de uma lenda.$"

MauvilleCity_PokemonCenter_1F_Text_IWishMorePeopleWereInterested:
	.string "Queria que mais gente se interessasse\n"
	.string "pelas minhas histórias épicas de\l"
	.string "TREINADORES lendários.$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameTitle::
	.string "A Lenda do Jogo Salvo$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameAction::
	.string "Jogos salvos$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Salvou o jogo {STR_VAR_1} vezes!\p"
	.string "Não há TREINADOR mais precavido do que\n"
	.string "{STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedTitle::
	.string "A Lenda da Moda$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedAction::
	.string "Modas lançadas$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Lançou novas modas {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} dita a moda em toda a região\n"
	.string "de HOENN!$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedTitle::
	.string "A Lenda do Pomar$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedAction::
	.string "FRUTAS plantadas$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Plantou FRUTAS {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} tem um amor lendário por\n"
	.string "FRUTAS!$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesTitle::
	.string "A Lenda da BICICLETA$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesAction::
	.string "BICICLETAS trocadas$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Trocou de BICICLETA {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve amar BICICLETAS do\n"
	.string "fundo do coração!$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsTitle::
	.string "A Lenda da Entrevista$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsAction::
	.string "Entrevistas dadas$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Deu entrevista {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve chamar muita atenção!$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesTitle::
	.string "A Lenda da Batalha$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesAction::
	.string "Batalhas$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Batalhou {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} nunca deve recusar uma\n"
	.string "chance de batalhar!$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtTitle::
	.string "A Lenda da Captura$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtAction::
	.string "POKéMON capturados$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Capturou {STR_VAR_1} POKéMON!\p"
	.string "{STR_VAR_3} é uma lenda da captura de\n"
	.string "POKéMON selvagens!$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtTitle::
	.string "A Lenda da Pesca$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtAction::
	.string "POKéMON pescados$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Pescou {STR_VAR_1} POKéMON!\p"
	.string "{STR_VAR_3} é uma lenda da pesca!$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedTitle::
	.string "A Lenda dos OVOS$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedAction::
	.string "OVOS chocados$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Chocou {STR_VAR_1} POKéMON de OVOS!\p"
	.string "{STR_VAR_3} é uma lenda em aquecer\n"
	.string "OVOS!$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedTitle::
	.string "A Lenda da Evolução$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedAction::
	.string "POKéMON evoluídos$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Fez {STR_VAR_1} POKéMON evoluírem!\p"
	.string "Ninguém entende mais de evolução do\n"
	.string "que {STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterTitle::
	.string "A Lenda do CENTRO POKéMON$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterAction::
	.string "Idas ao CENTRO POKéMON$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Curou POKéMON {STR_VAR_1} vezes nos\n"
	.string "CENTROS POKéMON!\p"
	.string "Ninguém ama mais os CENTROS POKéMON do\n"
	.string "que {STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeTitle::
	.string "A Lenda do Lar$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeAction::
	.string "Descansos em casa$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Curou POKéMON {STR_VAR_1} vezes em\n"
	.string "casa!\p"
	.string "Ninguém é mais caseiro do que\n"
	.string "{STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesTitle::
	.string "A Lenda do SAFARI$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesAction::
	.string "Idas à SAFARI ZONE$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Entrou na SAFARI ZONE {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "O lado selvagem de {STR_VAR_3} deve\n"
	.string "despertar na SAFARI ZONE!$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutTitle::
	.string "A Lenda do CUT$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutAction::
	.string "Usos de CUT$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Usou CUT {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar cortar coisas!$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashTitle::
	.string "A Lenda do ROCK SMASH$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashAction::
	.string "Rochas quebradas$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Usou ROCK SMASH {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} não deixa pedra sobre\n"
	.string "pedra!$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesTitle::
	.string "A Lenda da Mudança$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesAction::
	.string "Mudanças de BASE SECRETA$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Mudou a BASE SECRETA {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "{STR_VAR_3} adora se mudar!$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashTitle::
	.string "A Lenda do SPLASH$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashAction::
	.string "Usos de SPLASH$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Usou SPLASH {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar respingar por\n"
	.string "aí!$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleTitle::
	.string "A Lenda da Persistência$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleAction::
	.string "Usos de STRUGGLE$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Precisou de STRUGGLE {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "{STR_VAR_3} nunca se rende às\n"
	.string "dificuldades!$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsTitle::
	.string "A Lenda do CAÇA-NÍQUEIS$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsAction::
	.string "Jackpots no CAÇA-NÍQUEIS$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Ganhou o jackpot no CAÇA-NÍQUEIS\n"
	.string "{STR_VAR_1} vezes.\p"
	.string "{STR_VAR_3} teve muita sorte no\n"
	.string "CAÇA-NÍQUEIS!$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsTitle::
	.string "A Lenda da ROLETA$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsAction::
	.string "Vitórias seguidas na ROLETA$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Ganhou na ROLETA {STR_VAR_1} vezes\n"
	.string "seguidas.\p"
	.string "A bolinha da ROLETA sorriu para\n"
	.string "{STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesTitle::
	.string "A Lenda da TORRE$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesAction::
	.string "Desafios na TORRE DE BATALHA$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Desafiou a TORRE DE BATALHA\n"
	.string "{STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} busca a excelência na\n"
	.string "TORRE DE BATALHA!$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksTitle::
	.string "A Lenda da Mistura$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksAction::
	.string "{POKEBLOCK}S feitos$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Fez {POKEBLOCK}S {STR_VAR_1} vezes!\p"
	.string "Ninguém usa o BERRY BLENDER melhor do\n"
	.string "que {STR_VAR_3}!$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsTitle::
	.string "A Lenda dos CONCURSOS$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsAction::
	.string "CONCURSOS disputados$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Entrou em CONCURSOS {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar exibir seus\n"
	.string "POKéMON!$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsTitle::
	.string "A Lenda das FITAS de Ouro$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsAction::
	.string "CONCURSOS vencidos$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Venceu CONCURSOS {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve dominar os CONCURSOS\n"
	.string "como ninguém!$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedTitle::
	.string "A Lenda das Compras$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedAction::
	.string "Compras$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Fez compras em lojas {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve ter nascido para\n"
	.string "comprar.$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderTitle::
	.string "A Lenda do Tesouro$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderAction::
	.string "Usos de ITEMFINDER$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Usou o ITEMFINDER {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar vasculhar o\n"
	.string "chão atrás de itens!$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedTitle::
	.string "A Lenda da Chuva$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedAction::
	.string "Banhos de chuva$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Tomou chuva {STR_VAR_1} vezes!\p"
	.string "O carisma de {STR_VAR_3} deve atrair\n"
	.string "até a chuva!$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexTitle::
	.string "A Lenda da POKéDEX$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexAction::
	.string "Consultas à POKéDEX$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Abriu a POKéDEX {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar estudar\n"
	.string "POKéMON na POKéDEX!$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsTitle::
	.string "A Lenda das FITAS$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsAction::
	.string "FITAS recebidas$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Recebeu FITAS {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar colecionar\n"
	.string "FITAS!$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedTitle::
	.string "A Lenda do Barranco$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedAction::
	.string "Barrancos pulados$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Pulou barrancos {STR_VAR_1} vezes!\p"
	.string "Se há um barranco, {STR_VAR_3} não\n"
	.string "resiste!$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedTitle::
	.string "A Lenda da TV$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedAction::
	.string "Vezes vendo TV$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Viu TV {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve adorar TV!$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockTitle::
	.string "A Lenda do Relógio$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockAction::
	.string "Olhadas no relógio$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Olhou as horas {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} deve ser um exemplo de\n"
	.string "pontualidade.$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryTitle::
	.string "A Lenda da LOTERIA$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryAction::
	.string "LOTERIAS POKéMON vencidas$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Ganhou na LOTERIA POKéMON {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "{STR_VAR_3} deve ter muitos amigos para\n"
	.string "trocar POKéMON!$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareTitle::
	.string "A Lenda da CRECHE$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareAction::
	.string "POKéMON deixados na CRECHE$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Deixou POKéMON na CRECHE {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "{STR_VAR_3} leva a sério a criação de\n"
	.string "POKéMON!$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarTitle::
	.string "A Lenda do TELEFÉRICO$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarAction::
	.string "Viagens de TELEFÉRICO$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Andou de TELEFÉRICO {STR_VAR_1} vezes!\p"
	.string "{STR_VAR_3} vive num sobe e desce!$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsTitle::
	.string "A Lenda das Termas$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsAction::
	.string "Banhos nas termas$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsStory::
	.string "Esta é a lenda de {STR_VAR_3}.\p"
	.string "Tomou banho nas termas {STR_VAR_1}\n"
	.string "vezes!\p"
	.string "{STR_VAR_3} deve ter uma pele de bebê!$"


MauvilleCity_PokemonCenter_1F_EventScript_Storyteller::
	lock
	faceplayer
	setvar VAR_0x8008, 0
	setvar VAR_0x8009, 0
	setvar VAR_0x800A, 0
	setvar VAR_0x800B, 0
	msgbox MauvilleCity_PokemonCenter_1F_Text_WillYouHearMyTale, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	specialvar VAR_RESULT, StorytellerGetFreeStorySlot
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_KnowNoTales
	message MauvilleCity_PokemonCenter_1F_Text_WhichTaleToTell
	waitmessage
	special StorytellerStoryListMenu
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelStorySelection
	setvar VAR_0x8008, 1
	special Script_StorytellerDisplayStory
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, StorytellerUpdateStat
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_AreThereOtherTales
	goto MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale

MauvilleCity_PokemonCenter_1F_EventScript_CancelStorySelection::
	goto MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	end

MauvilleCity_PokemonCenter_1F_EventScript_AreThereOtherTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_CouldThereBeOtherLegends, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HasStorytellerAlreadyRecorded
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_StorytellerEnd
	goto MauvilleCity_PokemonCenter_1F_EventScript_DoYouHaveAnyTales

MauvilleCity_PokemonCenter_1F_EventScript_KnowNoTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_IKnowNoTales, MSGBOX_DEFAULT
MauvilleCity_PokemonCenter_1F_EventScript_DoYouHaveAnyTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_HaveYouAnyLegendaryTales, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	specialvar VAR_RESULT, Script_StorytellerInitializeRandomStat
	goto_if_eq VAR_RESULT, 1, MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale
	msgbox MauvilleCity_PokemonCenter_1F_Text_NotWorthyOfLegend, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDidStatXTimes, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller::
	msgbox MauvilleCity_PokemonCenter_1F_Text_StorytellerFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

@ Unused
MauvilleCity_PokemonCenter_1F_EventScript_WaitingForRecordMix::
	msgbox MauvilleCity_PokemonCenter_1F_Text_IWishMorePeopleWereInterested, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_StorytellerEnd::
	release
	end

@ Giddy
MauvilleCity_PokemonCenter_1F_Text_HearMyStory:
	.string "Eu sou GIDDY! Tenho uma história\n"
	.string "emocionante para você!\p"
	.string "Quer ouvir minha história?$"

MauvilleCity_PokemonCenter_1F_Text_GiddyFeelingTheBlues:
	.string "Oh… Agora fiquei triste…$"

MauvilleCity_PokemonCenter_1F_Text_AlsoIWasThinking:
	.string "E eu também estava pensando…$"

MauvilleCity_PokemonCenter_1F_Text_WeShouldChatAgain:
	.string "Acho que é só isso…\p"
	.string "Precisamos conversar de novo!\n"
	.string "Tchauzinho!$"

MauvilleCity_PokemonCenter_1F_EventScript_Giddy::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_HearMyStory, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_TryTellTale
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineGiddy
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTellTale::
	special GiddyShouldTellAnotherTale
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale::
	special GiddyShouldTellAnotherTale
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_GiddyStartNewTale
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales
	end

MauvilleCity_PokemonCenter_1F_EventScript_GiddyStartNewTale::
	msgbox MauvilleCity_PokemonCenter_1F_Text_AlsoIWasThinking, MSGBOX_DEFAULT
	goto MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale
	end

@ Giddy will continue to tell stories regardless of whether yes or no is selected below.
@ Each story there is a 10% chance it will be his last. Otherwise he will stop at 10 stories.
MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale::
	special GenerateGiddyLine
	special ShowFieldMessageStringVar4
	waitmessage
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineGiddy::
	msgbox MauvilleCity_PokemonCenter_1F_Text_GiddyFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WeShouldChatAgain, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToHearMySong:
	.string "Oi, eu sou o BARDO. Quer ouvir minha\n"
	.string "canção?$"

MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues1:
	.string "Oh… Agora fiquei triste…$"

MauvilleCity_PokemonCenter_1F_Text_WishICouldPlaySongForOthers:
	.string "Oh, que canção comovente… Queria poder\n"
	.string "tocá-la para mais gente…$"

MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToWriteSomeLyrics:
	.string "E então? Gostou da minha canção?\p"
	.string "Mas não estou nada contente com a\n"
	.string "letra.\p"
	.string "Que tal escrever uma letra nova para\n"
	.string "mim?$"

MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues2:
	.string "Oh… Agora fiquei triste…$"

MauvilleCity_PokemonCenter_1F_Text_LetMeSingItForYou:
	.string "Muito obrigado! Deixe-me cantá-la para\n"
	.string "você.$"

MauvilleCity_PokemonCenter_1F_Text_ThatHowYouWantedSongToGo:
	.string "Era assim que você queria a sua canção?$"

MauvilleCity_PokemonCenter_1F_Text_IllSingThisSongForAWhile:
	.string "Certo! Então é isso. Vou cantar esta\n"
	.string "canção por um tempo.$"

MauvilleCity_PokemonCenter_1F_Text_TeachWhatsHipAndHappening:
	.string "E aí! Me chamam de HIPSTER. Vou lhe\n"
	.string "ensinar o que está na moda.$"

MauvilleCity_PokemonCenter_1F_Text_IAlreadyTaughtYou:
	.string "Mas, ei, eu já lhe ensinei o que está na\n"
	.string "moda.\p"
	.string "Quero espalhar a novidade para outras\n"
	.string "pessoas.$"

MauvilleCity_PokemonCenter_1F_Text_IveGotNothingNewToTeach:
	.string "Mas, ei, você já sabe um monte sobre o\n"
	.string "que está na moda.\p"
	.string "Não tenho nada de novo para ensinar!$"

MauvilleCity_PokemonCenter_1F_Text_HaveYouHeardOfWord:
	.string "Ei, já ouviu falar de “{STR_VAR_1}”?\p"
	.string "O que quer dizer? Bem… Pergunte ao\n"
	.string "papai ou à mamãe, tá?$"
