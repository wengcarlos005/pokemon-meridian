RustboroCity_Flat1_2F_MapScripts::
	.byte 0

RustboroCity_Flat1_2F_EventScript_WaldasDad::
	lock
	faceplayer
	specialvar VAR_RESULT, TryBufferWaldaPhrase
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Flat1_2F_EventScript_WaldasDadFirstPhrase
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Flat1_2F_EventScript_WaldasDadNewPhrase

RustboroCity_Flat1_2F_EventScript_GivePhrase::
	special DoWaldaNamingScreen
	goto_if_eq VAR_0x8004, 1, RustboroCity_Flat1_2F_EventScript_CancelGivePhrase
	goto_if_eq VAR_0x8004, 2, RustboroCity_Flat1_2F_EventScript_CancelGiveFirstPhrase
	specialvar VAR_RESULT, TryGetWallpaperWithWaldaPhrase
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Flat1_2F_EventScript_WaldaLikesPhrase
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Flat1_2F_EventScript_WaldaDoesntLikePhrase
	end

RustboroCity_Flat1_2F_EventScript_WaldasDadFirstPhrase::
	msgbox RustboroCity_Flat1_2F_Text_HelloDoYouKnowFunnyPhrase, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase
	msgbox RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion, MSGBOX_DEFAULT
	goto RustboroCity_Flat1_2F_EventScript_GivePhrase

RustboroCity_Flat1_2F_EventScript_WaldasDadNewPhrase::
	msgbox RustboroCity_Flat1_2F_Text_BeenSayingXDoYouKnowBetterPhrase, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase
	msgbox RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion, MSGBOX_DEFAULT
	goto RustboroCity_Flat1_2F_EventScript_GivePhrase

RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase::
	msgbox RustboroCity_Flat1_2F_Text_OhIsThatRight, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_CancelGivePhrase::
	msgbox RustboroCity_Flat1_2F_Text_OhYouDontKnowAny, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_CancelGiveFirstPhrase::
	msgbox RustboroCity_Flat1_2F_Text_ThinkOfMyOwnPhrase, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll2, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldaLikesPhrase::
	msgbox RustboroCity_Flat1_2F_Text_LetsGiveItATry2, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_OhShesLaughing, MSGBOX_DEFAULT
	applymovement LOCALID_WALDAS_DAD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_Flat1_2F_Text_ThankYouIllGiveYouWallpaper, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldaDoesntLikePhrase::
	msgbox RustboroCity_Flat1_2F_Text_LetsGiveItATry, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda::
	turnobject LOCALID_WALDAS_DAD, DIR_EAST
	return

RustboroCity_Flat1_2F_EventScript_WaldasMom::
	msgbox RustboroCity_Flat1_2F_Text_ComingUpWithMealsIsHard, MSGBOX_NPC
	end

RustboroCity_Flat1_2F_EventScript_PokeDoll::
	msgbox RustboroCity_Flat1_2F_Text_ItsAPokemonPlushDoll, MSGBOX_SIGN
	end

RustboroCity_Flat1_2F_Text_ComingUpWithMealsIsHard:
	.string "Ah, todo dia é tão difícil…\p"
	.string "O que é difícil? Precisa perguntar?\p"
	.string "É decidir o que cozinhar todo santo dia.\p"
	.string "Não é nada fácil inventar refeições\n"
	.string "diariamente.$"

RustboroCity_Flat1_2F_Text_HelloDoYouKnowFunnyPhrase:
	.string "Ah, olá! Boas-vindas à casa dos PEPPER.\p"
	.string "Tenho uma pergunta. Você já cuidou de\n"
	.string "um bebê?\p"
	.string "Sabe, sou pai há pouco, então tudo é\n"
	.string "novo para mim.\p"
	.string "E tenho um problema. Minha filha WALDA\n"
	.string "quase não ri.\p"
	.string "Acho que riria se eu dissesse algo\n"
	.string "engraçado.\p"
	.string "Conhece alguma palavra ou frase\n"
	.string "divertida?$"

RustboroCity_Flat1_2F_Text_BeenSayingXDoYouKnowBetterPhrase:
	.string "Ultimamente digo “{STR_VAR_1}” para\n"
	.string "diverti-la.\p"
	.string "Conhece uma palavra ou frase melhor?$"

RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion:
	.string "Ah, que maravilha. Então, vamos ouvir\n"
	.string "sua sugestão.$"

RustboroCity_Flat1_2F_Text_OhIsThatRight:
	.string "Ah, é?\p"
	.string "Bem, se tiver uma boa sugestão, sou\n"
	.string "todo ouvidos.$"

RustboroCity_Flat1_2F_Text_LetsGiveItATry2:
	.string "Ah, entendo. Bem, vamos experimentar?$"

RustboroCity_Flat1_2F_Text_OhShesLaughing:
	.string "{STR_VAR_1}. {STR_VAR_1}.\p"
	.string "Oh, sim! Ela riu! Ah, estou tão contente\n"
	.string "quanto ela!$"

RustboroCity_Flat1_2F_Text_LetsGiveItATry:
	.string "Ah, entendo. Bem, vamos experimentar?$"

RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll:
	.string "{STR_VAR_1}. {STR_VAR_1}.\p"
	.string "Hmmm… Nem um sorriso. Talvez a WALDA\n"
	.string "seja uma criança séria…$"

RustboroCity_Flat1_2F_Text_ThinkOfMyOwnPhrase:
	.string "Ah, então não conhece nenhuma. Vou ter\n"
	.string "que pensar sozinho.\p"
	.string "Hmm… Que tal “{STR_VAR_1}”? Vamos ver\n"
	.string "se funciona.$"

RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll2:
	.string "{STR_VAR_1}. {STR_VAR_1}.\p"
	.string "Hmmm… Nem um sorriso. Talvez a WALDA\n"
	.string "seja uma criança séria…$"

RustboroCity_Flat1_2F_Text_OhYouDontKnowAny:
	.string "Ah, então não conhece nenhuma. Acho\n"
	.string "que vou tentar com a que usei antes.\p"
	.string "Enfim, se tiver uma boa sugestão, não\n"
	.string "deixe de me contar, tá?$"

RustboroCity_Flat1_2F_Text_ThankYouIllGiveYouWallpaper:
	.string "Obrigado!\p"
	.string "Graças a você, minha querida WALDA riu\n"
	.string "para mim!\p"
	.string "Na verdade, posso não parecer grande\n"
	.string "coisa, mas sou um dos melhores\l"
	.string "pesquisadores da DEVON.\p"
	.string "Então, que tal eu fazer algo por você?\p"
	.string "Já sei, vou incluir novos papéis de\n"
	.string "parede para as CAIXAS do Sistema de\l"
	.string "Armazenamento POKéMON.\p"
	.string "No menu de papéis de parede, escolha\n"
	.string "“AMIGOS”.\p"
	.string "Assim você terá acesso aos novos\n"
	.string "desenhos.$"

RustboroCity_Flat1_2F_Text_ItsAPokemonPlushDoll:
	.string "É um BONECO POKéMON de pelúcia!$"

