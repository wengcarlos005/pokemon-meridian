@ All the LOCALID constants used in this file are essentially redundant.
@ They're all used to have the NPC the player talked to turn back so they're facing
@ their original direction (because they're watching/participating in the contests).
@ They could all be substituted for VAR_LAST_TALKED.
LilycoveCity_ContestHall_MapScripts::
	.byte 0

LilycoveCity_ContestHall_EventScript_Boy1::
	msgbox LilycoveCity_ContestHall_Text_TodayWonSmartnessContest, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Boy2::
	msgbox LilycoveCity_ContestHall_Text_EnteredBunchOfContests, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Girl::
	msgbox LilycoveCity_ContestHall_Text_ManWhoWonEarlierHadPokeblocks, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Sailor::
	msgbox LilycoveCity_ContestHall_Text_IsntThisPlaceHumongous, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_SmartContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EnteredWrongContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_RaisedMonToBeSmart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience1::
	msgbox LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_StillLoveSmartnessContests, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_OverdidGrooming, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_InTheMiddleOfContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyAzurillWasDistracted, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_NeverWonBattleButContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PetalDanceIsMarvel, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience1::
	lockall
	applymovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_ContestHall_Text_MyChildIsInContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 25
	msgbox LilycoveCity_ContestHall_Text_ComeOnDear, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyStageSign::
	msgbox LilycoveCity_ContestHall_Text_BeautyContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_CuteStageSign::
	msgbox LilycoveCity_ContestHall_Text_CuteContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartStageSign::
	msgbox LilycoveCity_ContestHall_Text_SmartContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_Text_TodayWonSmartnessContest:
	.string "Este POKéMON já venceu o CONCURSO DE\n"
	.string "BELEZA daqui.\p"
	.string "E adivinhe: hoje ele venceu o de\n"
	.string "INTELIGÊNCIA!\p"
	.string "Meu talento assusta até a mim…$"

LilycoveCity_ContestHall_Text_EnteredBunchOfContests:
	.string "Já entrei em vários CONCURSOS, então\n"
	.string "estou pegando o jeito.\p"
	.string "No CONCURSO DE ESTILO, golpes\n"
	.string "estilosos agradam o público.\p"
	.string "Mas golpes espertos ou fofos não\n"
	.string "agradam, por exemplo.$"

LilycoveCity_ContestHall_Text_ManWhoWonEarlierHadPokeblocks:
	.string "O rapaz que ganhou antes tinha um\n"
	.string "monte de {POKEBLOCK}S diferentes.\p"
	.string "Será que dá para ganhar com tantos\n"
	.string "assim?$"

LilycoveCity_ContestHall_Text_IsntThisPlaceHumongous:
	.string "Uou, que lugar gigantesco!\p"
	.string "A tensão no ar… É bem diferente de um\n"
	.string "salão do interior.$"

LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal:
	.string "APRESENTADOR: Certo, POKéMON\n"
	.string "INTELIGENTES e TREINADORES, prontos?!\p"
	.string "Mostrem o seu melhor! Que comecem as\n"
	.string "apresentações!$"

LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest:
	.string "JUIZ: Está gostando do CONCURSO?\p"
	.string "Volte com três amigos, e todos podem\n"
	.string "participar!$"

LilycoveCity_ContestHall_Text_EnteredWrongContest:
	.string "Aiaiaiai… Entrei no CONCURSO errado.\p"
	.string "Inscrevi este POKéMON durão no\n"
	.string "CONCURSO DE INTELIGÊNCIA…\p"
	.string "Vamos, impressione com um ROCK SMASH\n"
	.string "inteligente.$"

LilycoveCity_ContestHall_Text_RaisedMonToBeSmart:
	.string "Passei muitos anos, e gastei toda a\n"
	.string "minha sabedoria, criando este POKéMON\l"
	.string "inteligente.\p"
	.string "Ele não vai perder fácil para o POKéMON\n"
	.string "de um novato.\p"
	.string "Minha querida esposa, está vendo?$"

LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext:
	.string "Aí está!\p"
	.string "Se meu POKéMON fizer um golpe esperto\n"
	.string "agora, o público vai ao delírio!$"

LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife:
	.string "Ah, minha nossa!\p"
	.string "O LEECH LIFE do meu ZUBAT querido é tão\n"
	.string "fofo que usei sem parar!\p"
	.string "Mas essa gente malvada não aprecia!$"

LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa:
	.string "Kiyaaah! O senhor é lindo, vovô!$"

LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves:
	.string "Mesmo com o mesmo POKéMON, cada\n"
	.string "TREINADOR usa golpes diferentes na\l"
	.string "apresentação.\p"
	.string "É como os estilos diferentes de\n"
	.string "batalha.$"

LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers:
	.string "Acho os POKéMON mais inteligentes que\n"
	.string "os TREINADORES. Muito mais.$"

LilycoveCity_ContestHall_Text_StillLoveSmartnessContests:
	.string "No fim das contas, ainda adoro\n"
	.string "CONCURSOS DE INTELIGÊNCIA.\p"
	.string "Aquele verde intelectual… É tão… tão…\n"
	.string "legal.$"

LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest:
	.string "APRESENTADOR: Também vai entrar no\n"
	.string "CONCURSO DE BELEZA? Boa sorte!$"

LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty:
	.string "JUIZ: Ah, todo POKéMON aqui é um modelo\n"
	.string "de beleza!\p"
	.string "Quase me esqueci de dar as notas!$"

LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty:
	.string "Um POKéMON tão lindo… Não existe outro\n"
	.string "igual.\p"
	.string "Todos os olhos ficarão grudados na\n"
	.string "minha beleza.$"

LilycoveCity_ContestHall_Text_OverdidGrooming:
	.string "Buááá!\p"
	.string "Escovei e arrumei meu POKéMON com todo\n"
	.string "o cuidado para o CONCURSO…\p"
	.string "Mas exagerei… O pelo dele ficou todo\n"
	.string "arrepiado…\p"
	.string "O que eu faço?$"

LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam:
	.string "Este AURORA BEAM é tão ofuscante que o\n"
	.string "JUIZ não vai conseguir ver.\p"
	.string "Hã, espere aí… Então não vai adiantar\n"
	.string "nada!$"

LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe:
	.string "Este POKéMON bonito é igualzinho a mim\n"
	.string "quando eu era jovem.\p"
	.string "Assim que falei isso, meu marido cuspiu\n"
	.string "o café.\p"
	.string "Eu disse algo engraçado?$"

LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy:
	.string "Sabe, ganhar um CONCURSO DE BELEZA me\n"
	.string "deixa feliz. Mais que o normal, pelo\l"
	.string "menos.$"

LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon:
	.string "Wahahahah!\p"
	.string "Olhe só todos esses POKéMON lindos!\n"
	.string "Adoro esse tipo de glamour!$"

LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone:
	.string "Nem sempre dá para ganhar só com a\n"
	.string "beleza.\p"
	.string "Você precisa escovar seu POKéMON até\n"
	.string "brilhar, como o meu.$"

LilycoveCity_ContestHall_Text_InTheMiddleOfContest:
	.string "APRESENTADOR: Opa! Olá! Estamos no meio\n"
	.string "de um CONCURSO!\p"
	.string "Entre pelo balcão de inscrição, tá?$"

LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals:
	.string "JUIZ: Ah, que apresentações charmosas\n"
	.string "e fofas!\p"
	.string "Ah, minha nossa! Que WATER SPORT mais\n"
	.string "adorável!$"

LilycoveCity_ContestHall_Text_MyAzurillWasDistracted:
	.string "Ah, não… Meu querido AZURILL se\n"
	.string "distraiu com outro POKéMON.$"

LilycoveCity_ContestHall_Text_NeverWonBattleButContest:
	.string "Meu POKéMON nunca venceu uma batalha,\n"
	.string "mas num CONCURSO, cuidado com ele!$"

LilycoveCity_ContestHall_Text_PetalDanceIsMarvel:
	.string "O PETAL DANCE do meu POKéMON é uma\n"
	.string "maravilha de elegância.\p"
	.string "Não deixo ninguém atrapalhar a\n"
	.string "apresentação.$"

LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter:
	.string "Os POKéMON de todos são muito fofos.\p"
	.string "Mas, se o meu fizesse uma apresentação\n"
	.string "fofa…\p"
	.string "Com certeza seria muito mais fofo que\n"
	.string "os outros.$"

LilycoveCity_ContestHall_Text_MyChildIsInContest:
	.string "Meu filho está neste CONCURSO.$"

LilycoveCity_ContestHall_Text_ComeOnDear:
	.string "Vamos, meu bem. Força! Seu POKéMON é o\n"
	.string "melhor!$"

LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest:
	.string "Acho que aquela menina ali é a mais fofa\n"
	.string "de todas.\p"
	.string "O quê? Estão julgando os POKéMON?$"

LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn:
	.string "Ahh, ver tantos POKéMON fofos me dá\n"
	.string "vontade de ter o meu!\p"
	.string "Vou pegar alguns!$"

LilycoveCity_ContestHall_Text_BeautyContestStage:
	.string "PALCO DO CONCURSO DE BELEZA\n"
	.string "ENCANTE-SE COM POKéMON LINDOS!$"

LilycoveCity_ContestHall_Text_CuteContestStage:
	.string "PALCO DO CONCURSO DE FOFURA\n"
	.string "DERRETA-SE COM POKéMON FOFOS!$"

LilycoveCity_ContestHall_Text_SmartContestStage:
	.string "PALCO DO CONCURSO DE INTELIGÊNCIA\n"
	.string "IMPRESSIONE-SE COM POKéMON ESPERTOS!$"

