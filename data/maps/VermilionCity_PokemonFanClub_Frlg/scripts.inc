.set SPOKE_TO_WOMAN_LAST,   FLAG_TEMP_2
.set SPOKE_TO_FAT_MAN_LAST, FLAG_TEMP_3

VermilionCity_PokemonFanClub_Frlg_MapScripts::
	.byte 0

VermilionCity_PokemonFanClub_EventScript_Chairman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BIKE_VOUCHER, VermilionCity_PokemonFanClub_EventScript_AlreadyHeardStory
	msgbox VermilionCity_PokemonFanClub_Text_DidYouComeToHearAboutMyMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VermilionCity_PokemonFanClub_EventScript_ChairmanStory
	msgbox VermilionCity_PokemonFanClub_Text_ComeBackToHearStory
	release
	end

VermilionCity_PokemonFanClub_EventScript_AlreadyHeardStory::
	msgbox VermilionCity_PokemonFanClub_Text_DidntComeToSeeAboutMonsAgain
	release
	end

VermilionCity_PokemonFanClub_EventScript_ChairmanStory::
	msgbox VermilionCity_PokemonFanClub_Text_ChairmansStory
	checkitemspace ITEM_BIKE_VOUCHER
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_PokemonFanClub_EventScript_NoRoomForBikeVoucher
	setflag FLAG_GOT_BIKE_VOUCHER
	giveitem_msg VermilionCity_PokemonFanClub_Text_ReceivedBikeVoucherFromChairman, ITEM_BIKE_VOUCHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox VermilionCity_PokemonFanClub_Text_ExplainBikeVoucher
	release
	end

VermilionCity_PokemonFanClub_EventScript_NoRoomForBikeVoucher::
	msgbox VermilionCity_PokemonFanClub_Text_MakeRoomForThis
	release
	end

VermilionCity_PokemonFanClub_EventScript_WorkerF::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, VermilionCity_PokemonFanClub_EventScript_WorkerFGameClear
	msgbox VermilionCity_PokemonFanClub_Text_ChairmanVeryVocalAboutPokemon
	release
	end

VermilionCity_PokemonFanClub_EventScript_WorkerFGameClear::
	famechecker FAMECHECKER_DAISY, 1
	msgbox VermilionCity_PokemonFanClub_Text_ChairmanReallyAdoresHisMons
	release
	end

VermilionCity_PokemonFanClub_EventScript_Woman::
	lock
	faceplayer
	goto_if_set SPOKE_TO_FAT_MAN_LAST, VermilionCity_PokemonFanClub_EventScript_WomanSpokeToFatMan
	msgbox VermilionCity_PokemonFanClub_Text_AdoreMySeel
	closemessage
	applymovement LOCALID_POKEMON_FAN_CLUB_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag SPOKE_TO_WOMAN_LAST
	release
	end

VermilionCity_PokemonFanClub_EventScript_WomanSpokeToFatMan::
	msgbox VermilionCity_PokemonFanClub_Text_SeelFarMoreAttractive
	closemessage
	applymovement LOCALID_POKEMON_FAN_CLUB_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	clearflag SPOKE_TO_FAT_MAN_LAST
	release
	end

VermilionCity_PokemonFanClub_EventScript_FatMan::
	lock
	faceplayer
	goto_if_set SPOKE_TO_WOMAN_LAST, VermilionCity_PokemonFanClub_EventScript_FatManSpokeToWoman
	msgbox VermilionCity_PokemonFanClub_Text_AdmirePikachusTail
	closemessage
	applymovement LOCALID_POKEMON_FAN_CLUB_FAT_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag SPOKE_TO_FAT_MAN_LAST
	release
	end

VermilionCity_PokemonFanClub_EventScript_FatManSpokeToWoman::
	msgbox VermilionCity_PokemonFanClub_Text_PikachuTwiceAsCute
	closemessage
	applymovement LOCALID_POKEMON_FAN_CLUB_FAT_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	clearflag SPOKE_TO_WOMAN_LAST
	release
	end

VermilionCity_PokemonFanClub_EventScript_Pikachu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox VermilionCity_PokemonFanClub_Text_Pikachu
	waitmoncry
	release
	end

VermilionCity_PokemonFanClub_EventScript_Seel::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SEEL, CRY_MODE_NORMAL
	msgbox VermilionCity_PokemonFanClub_Text_Seel
	waitmoncry
	release
	end

VermilionCity_PokemonFanClub_EventScript_RulesSign1::
	msgbox VermilionCity_PokemonFanClub_Text_ListenPolitelyToOtherTrainers, MSGBOX_SIGN
	end

VermilionCity_PokemonFanClub_EventScript_RulesSign2::
	msgbox VermilionCity_PokemonFanClub_Text_SomeoneBragsBragBack, MSGBOX_SIGN
	end

VermilionCity_PokemonFanClub_Text_AdmirePikachusTail::
	.string "Não quer admirar o rabinho adorável do\n"
	.string "meu PIKACHU?$"

VermilionCity_PokemonFanClub_Text_PikachuTwiceAsCute::
	.string "Hunf!\p"
	.string "O meu PIKACHU é duas vezes mais fofo\n"
	.string "que aquele!$"

VermilionCity_PokemonFanClub_Text_AdoreMySeel::
	.string "Eu adoro o meu SEEL! Ele é tão querido!\p"
	.string "Quando eu o abraço, ele faz “Kyuuuh”!$"

VermilionCity_PokemonFanClub_Text_SeelFarMoreAttractive::
	.string "Ora essa!\p"
	.string "O meu SEEL é muito mais bonito. O dobro,\n"
	.string "eu diria.$"

VermilionCity_PokemonFanClub_Text_Pikachu::
	.string "PIKACHU: Chu! Pikachu!$"

VermilionCity_PokemonFanClub_Text_Seel::
	.string "SEEL: Kyuoo!$"

VermilionCity_PokemonFanClub_Text_DidYouComeToHearAboutMyMons::
	.string "Eu presido o Fã-Clube de POKéMON!\p"
	.string "Crio mais de cem POKéMON!\p"
	.string "E sou muito exigente quando o assunto\n"
	.string "é POKéMON! Ah, se sou!\p"
	.string "Então…\p"
	.string "Você veio ouvir sobre os meus POKéMON?$"

VermilionCity_PokemonFanClub_Text_ChairmansStory::
	.string "Ótimo! Então escute!\p"
	.string "O meu RAPIDASH favorito…\p"
	.string "É…fofo…lindo…esperto…\n"
	.string "e…incrível…você não acha?… ah,\l"
	.string "sim…é…deslumbrante… gentil…uma graça!\p"
	.string "Abraçar…quando…dorme…quentinho e\n"
	.string "macio…espetacular… arrebatador… …Opa!\l"
	.string "Olha a hora! Prendi você tempo demais!\p"
	.string "Agradeço por me ouvir! Quero que fique\n"
	.string "com isto!$"

VermilionCity_PokemonFanClub_Text_ReceivedBikeVoucherFromChairman::
	.string "{PLAYER} recebeu um BIKE VOUCHER do\n"
	.string "PRESIDENTE.$"

VermilionCity_PokemonFanClub_Text_ExplainBikeVoucher::
	.string "Leve esse BIKE VOUCHER à LOJA DE\n"
	.string "BICICLETAS de CERULEAN CITY.\p"
	.string "Troque por uma BICICLETA, de graça!\p"
	.string "Não se preocupe: o meu FEAROW favorito\n"
	.string "me leva com FLY aonde eu quiser.\p"
	.string "Então não preciso de BICICLETA.\p"
	.string "Espero que você goste de pedalar!$"

VermilionCity_PokemonFanClub_Text_ComeBackToHearStory::
	.string "Ah. Volte quando quiser ouvir a minha\n"
	.string "história!$"

VermilionCity_PokemonFanClub_Text_DidntComeToSeeAboutMonsAgain::
	.string "Olá, {PLAYER}!\p"
	.string "Veio ouvir de novo sobre os meus\n"
	.string "POKéMON?\p"
	.string "Não? Que pena!$"

VermilionCity_PokemonFanClub_Text_MakeRoomForThis::
	.string "Abra espaço para isto!$"

VermilionCity_PokemonFanClub_Text_ChairmanVeryVocalAboutPokemon::
	.string "O nosso PRESIDENTE fala muito sobre\n"
	.string "POKéMON.$"

VermilionCity_PokemonFanClub_Text_ListenPolitelyToOtherTrainers::
	.string "Vamos ouvir os outros TREINADORES com\n"
	.string "educação!$"

VermilionCity_PokemonFanClub_Text_SomeoneBragsBragBack::
	.string "Se alguém se gabar, gabe-se também!$"

VermilionCity_PokemonFanClub_Text_ChairmanReallyAdoresHisMons::
	.string "O nosso PRESIDENTE adora mesmo os\n"
	.string "POKéMON dele.\p"
	.string "Mas acho que a pessoa de quem os\n"
	.string "POKéMON mais gostam é a DAISY.$"
