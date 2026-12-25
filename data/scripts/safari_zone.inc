SafariZone_EventScript_OutOfBallsMidBattle::
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS_MID_BATTLE
	safari_exitnowarp
	end

SafariZone_EventScript_Exit::
	safari_exit
	end

SafariZone_EventScript_RetirePrompt::
	lockall
	msgbox SafariZone_Text_WouldYouLikeToExit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SafariZone_EventScript_Retire
	releaseall
	end

SafariZone_EventScript_Retire::
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_RETIRING
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_TimesUp::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_TimesUp
	waitmessage
	waitbuttonpress
	releaseall
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_STEPS
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_OutOfBalls::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_OutOfBalls
	waitmessage
	waitbuttonpress
	releaseall
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS
	goto SafariZone_EventScript_Exit

EventScript_PokeBlockFeeder::
	lockall
	special GetPokeblockFeederInFront
	goto_if_ne VAR_RESULT, 0xFFFF, SafariZone_EventScript_PokeblockPresent
	msgbox SafariZone_Text_PlacePokeblockOnFeeder, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SafariZone_EventScript_ChoosePokeblock
	releaseall
	end

SafariZone_EventScript_ChoosePokeblock::
	fadescreen FADE_TO_BLACK
	special OpenPokeblockCaseOnFeeder
	goto_if_ne VAR_RESULT, 0xFFFF, SafariZone_EventScript_PokeblockPlaced
	releaseall
	end

SafariZone_EventScript_PokeblockPlaced::
	message SafariZone_Text_PokeblockWasPlaced
	waitmessage
	waitbuttonpress
	releaseall
	end

SafariZone_EventScript_PokeblockPresent::
	message SafariZone_Text_PokeblockStillHere
	waitmessage
	waitbuttonpress
	releaseall
	end

SafariZone_Text_WouldYouLikeToExit:
	.string "Quer sair da SAFARI ZONE agora?$"

SafariZone_Text_TimesUp:
	.string "Din-don! O tempo acabou! Seu Jogo do\n"
	.string "SAFARI terminou.$"

SafariZone_Text_OutOfBalls:
	.string "Suas SAFARI BALLS acabaram. Seu Jogo\n"
	.string "do SAFARI terminou.$"

SafariZone_Text_PlacePokeblockOnFeeder:
	.string "Quer pôr um {POKEBLOCK} no COMEDOURO DE\n"
	.string "{POKEBLOCK}S?$"

SafariZone_Text_PokeblockStillHere:
	.string "O {STR_VAR_1} que você deixou ainda\n"
	.string "está aqui.$"

SafariZone_Text_PokeblockWasPlaced:
	.string "O {STR_VAR_1} foi posto no COMEDOURO DE\n"
	.string "{POKEBLOCK}S.$"

Route121_SafariZoneEntrance_Text_WelcomeToSafariZone:
	.string "Boas-vindas à SAFARI ZONE!\p"
	.string "Aqui você vê muitos tipos de POKéMON\n"
	.string "raros em HOENN.\p"
	.string "E em estado selvagem, no seu habitat\n"
	.string "natural.\p"
	.string "Além disso, abrimos os portões aos\n"
	.string "TREINADORES POKéMON.\p"
	.string "Pode capturar POKéMON e levar para\n"
	.string "casa!\p"
	.string "Entre e divirta-se na SAFARI ZONE!$"

Route121_SafariZoneEntrance_Text_WelcomeFirstTime:
	.string "Boas-vindas à SAFARI ZONE! É a sua\n"
	.string "primeira vez aqui?$"

Route121_SafariZoneEntrance_Text_ComeInAndEnjoy:
	.string "Entre e divirta-se na SAFARI ZONE!$"

Route121_SafariZoneEntrance_Text_FirstTimeInfo:
	.string "Ao entrar na SAFARI ZONE, você começa\n"
	.string "com 30 SAFARI BALLS para capturar\l"
	.string "POKéMON.\p"
	.string "O Jogo do SAFARI termina quando as\n"
	.string "SAFARI BALLS acabam ou depois de 500\l"
	.string "passos.\p"
	.string "Entre e divirta-se na SAFARI ZONE!$"

Route121_SafariZoneEntrance_Text_WouldYouLikeToPlay:
	.string "Boas-vindas à SAFARI ZONE!\p"
	.string "Capture à vontade por só ¥500! Quer\n"
	.string "jogar o Jogo do SAFARI?$"

Route121_SafariZoneEntrance_Text_PlayAnotherTime:
	.string "Certo. Venha jogar outra hora!$"

Route121_SafariZoneEntrance_Text_NotEnoughMoney:
	.string "Você não tem dinheiro suficiente.\n"
	.string "Desculpe.$"

Route121_SafariZoneEntrance_Text_ThatWillBe500Please:
	.string "São ¥500, por favor.$"

Route121_SafariZoneEntrance_Text_HereAreYourSafariBalls:
	.string "Aqui estão suas SAFARI BALLS.$"

Route121_SafariZoneEntrance_Text_Received30SafariBalls:
	.string "{PLAYER} recebeu 30 SAFARI BALLS.$"

Route121_SafariZoneEntrance_Text_PleaseEnjoyYourself:
	.string "Avisaremos quando o seu jogo acabar.\p"
	.string "Até lá, divirta-se! Boa excursão\n"
	.string "selvagem!$"

Route121_SafariZoneEntrance_Text_PCIsFull:
	.string "Com licença! A CAIXA do seu PC está\n"
	.string "cheia.$"

Route121_SafariZoneEntrance_Text_YouNeedPokeblockCase:
	.string "Com licença! Parece que você não tem um\n"
	.string "{POKEBLOCK} CASE.\p"
	.string "O Jogo do SAFARI rende muito mais com\n"
	.string "{POKEBLOCK}S.\p"
	.string "Volte com um {POKEBLOCK} CASE.\p"
	.string "Você consegue um no SALÃO DE\n"
	.string "CONCURSOS de LILYCOVE.$"

SafariZone_South_Text_StillHaveTimeExit:
	.string "Você ainda tem tempo. Quer sair da\n"
	.string "SAFARI ZONE agora?$"

SafariZone_South_Text_EnjoyTheRestOfYourAdventure:
	.string "Aproveite o resto da sua aventura\n"
	.string "selvagem!$"

SafariZone_South_Text_ExitEarlyThankYouForPlaying:
	.string "Certo.\p"
	.string "Vou recolher as SAFARI BALLS que\n"
	.string "sobraram.\p"
	.string "Obrigado por jogar. Esperamos ver você\n"
	.string "de novo.$"

SafariZone_South_Text_GoodLuck:
	.string "Boa sorte!\p"
	.string "Se precisar de algo, é só me falar!$"

SafariZone_South_Text_Boy:
	.string "Sabia?\p"
	.string "Se você põe um {POKEBLOCK} naquela caixa\n"
	.string "quadrada, os POKéMON se juntam em\l"
	.string "volta.$"

SafariZone_South_Text_Man:
	.string "Quero ir mais fundo, mas esqueci de\n"
	.string "trazer uma BICICLETA.\p"
	.string "Algo me diz que há POKéMON raros nas\n"
	.string "áreas mais afastadas.$"

SafariZone_Southwest_Text_Woman:
	.string "Às vezes jogo um {POKEBLOCK} para um\n"
	.string "POKéMON e ele nem liga.\p"
	.string "Será que os POKéMON têm preferências\n"
	.string "na comida?$"

SafariZone_Northwest_Text_Man:
	.string "Uf… Uf… Eu… cheguei até aqui… mas…\p"
	.string "Estou sem fôlego… Não tenho energia\n"
	.string "para capturar POKéMON…$"

SafariZone_North_Text_Fisherman:
	.string "Minha missão é achar POKéMON de ÁGUA\n"
	.string "que não se veem em HOENN.\p"
	.string "Você sabe onde fica o lago?$"

SafariZone_North_Text_Man:
	.string "Vou capturar muitos POKéMON raros aqui\n"
	.string "e trocar com meus amigos!$"

SafariZone_South_Text_Youngster:
	.string "Pus um {POKEBLOCK} no COMEDOURO, mas\n"
	.string "parece que sumiu.\p"
	.string "Acho que um POKéMON comeu sem eu\n"
	.string "perceber.$"

Route121_SafariZoneEntrance_Text_TrainerTip:
	.string "DICA DE TREINADOR DA SAFARI ZONE!\p"
	.string "Jogue {POKEBLOCK}S nos POKéMON selvagens\n"
	.string "para que fujam menos.$"

SafariZone_Southwest_Text_RestHouseSign:
	.string "“Descanse seus pés cansados.” CASA DE\n"
	.string "REPOUSO$"

SafariZone_RestHouse_Text_Youngster:
	.string "Não tenho {POKEBLOCK}S, mas capturei um\n"
	.string "bom número de POKéMON.\p"
	.string "Sua chance de captura aumenta se\n"
	.string "chegar mais perto antes de jogar uma\l"
	.string "SAFARI BALL.$"

SafariZone_RestHouse_Text_PsychicM:
	.string "Com {POKEBLOCK}S, os POKéMON selvagens\n"
	.string "não fogem tão depressa.\p"
	.string "Não adianta muito dar {POKEBLOCK}S aos\n"
	.string "que já não fogem.$"

SafariZone_RestHouse_Text_FatMan:
	.string "Se puser um {POKEBLOCK} no COMEDOURO, os\n"
	.string "POKéMON são atraídos.\p"
	.string "Acho que POKéMON de natureza parecida\n"
	.string "gostam do mesmo {POKEBLOCK}.$"

SafariZone_South_Text_AreaOffLimits1:
	.string "Esta área ainda está em obras. Entrada\n"
	.string "proibida, desculpe!$"

SafariZone_Southeast_Text_ExpansionIsFinished:
	.string "A ampliação da SAFARI ZONE terminou.\p"
	.string "Esperamos que goste da área nova.$"

SafariZone_South_Text_AreaOffLimits2:
	.string "Esta área ainda está em obras. Entrada\n"
	.string "proibida, desculpe!$"

SafariZone_Southeast_Text_LittleGirl:
	.string "Uau! Iupi! Nunca vi nenhum destes\n"
	.string "POKéMON!$"

SafariZone_Southeast_Text_FatMan:
	.string "Os POKéMON desta área são todos novos\n"
	.string "para mim.\p"
	.string "E ainda posso capturar esses POKéMON\n"
	.string "raros! Demais!$"

SafariZone_Southeast_Text_RichBoy:
	.string "Os POKéMON daqui parecem vir de fora de\n"
	.string "HOENN.$"

SafariZone_Northeast_Text_Boy:
	.string "Só me sobraram umas SAFARI BALLS.\p"
	.string "Está difícil decidir o que capturar.$"

SafariZone_Northeast_Text_Woman:
	.string "Ouvi dizer que dá para ver PIKACHU aqui.\n"
	.string "Onde será que ele está?$"

SafariZone_Northeast_Text_Girl:
	.string "Ai, que droga! Não consigo capturar\n"
	.string "nada!\p"
	.string "Se não capturar algo, vou jogar fora o\n"
	.string "dinheiro da entrada!$"
