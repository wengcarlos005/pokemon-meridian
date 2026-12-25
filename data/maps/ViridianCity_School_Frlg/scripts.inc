ViridianCity_School_Frlg_MapScripts::
	.byte 0

ViridianCity_School_EventScript_Lass::
	lock
	faceplayer
	msgbox ViridianCity_School_Text_TryingToMemorizeNotes
	closemessage
	applymovement LOCALID_SCHOOL_LASS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

ViridianCity_School_EventScript_Woman::
	lock
	faceplayer
	msgbox ViridianCity_School_Text_ReadBlackboardCarefully
	closemessage
	applymovement LOCALID_SCHOOL_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_School_EventScript_Notebook::
	lockall
	msgbox ViridianCity_School_Text_NotebookFirstPage
	msgbox ViridianCity_School_Text_TurnThePage, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_School_EventScript_StopReadingNotebook
	msgbox ViridianCity_School_Text_NotebookSecondPage
	msgbox ViridianCity_School_Text_TurnThePage, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_School_EventScript_StopReadingNotebook
	msgbox ViridianCity_School_Text_NotebookThirdPage
	msgbox ViridianCity_School_Text_TurnThePage, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_School_EventScript_StopReadingNotebook
	msgbox ViridianCity_School_Text_NotebookFourthPage
	applymovement LOCALID_SCHOOL_LASS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox ViridianCity_School_Text_HeyDontLookAtMyNotes
	releaseall
	end

ViridianCity_School_EventScript_StopReadingNotebook::
	releaseall
	end

ViridianCity_School_EventScript_Blackboard::
	lockall
	msgbox ViridianCity_School_Text_BlackboardListsStatusProblems
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ChooseBlackboardTopic::
	message ViridianCity_School_Text_ReadWhichTopic
	waitmessage
	multichoicegrid 7, 1, MULTI_STATUS_INFO, 3, FALSE
	switch VAR_RESULT
	case 0, ViridianCity_School_EventScript_ReadSleep
	case 1, ViridianCity_School_EventScript_ReadPoison
	case 2, ViridianCity_School_EventScript_ReadParalysis
	case 3, ViridianCity_School_EventScript_ReadBurn
	case 4, ViridianCity_School_EventScript_ReadFreeze
	case 5, ViridianCity_School_EventScript_ExitBlackboard
	case 127, ViridianCity_School_EventScript_ExitBlackboard
	end

ViridianCity_School_EventScript_ReadSleep::
	msgbox ViridianCity_School_Text_ExplainSleep
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ReadBurn::
	msgbox ViridianCity_School_Text_ExplainBurn
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ReadPoison::
	msgbox ViridianCity_School_Text_ExplainPoison
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ReadFreeze::
	msgbox ViridianCity_School_Text_ExplainFreeze
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ReadParalysis::
	msgbox ViridianCity_School_Text_ExplainParalysis
	goto ViridianCity_School_EventScript_ChooseBlackboardTopic
	end

ViridianCity_School_EventScript_ExitBlackboard::
	releaseall
	end

ViridianCity_School_Text_TryingToMemorizeNotes::
	.string "Ufa! Estou tentando decorar todas as\n"
	.string "minhas anotações.$"

ViridianCity_School_Text_ReadBlackboardCarefully::
	.string "Certo!\p"
	.string "Leia com atenção o que está no quadro!$"

ViridianCity_School_Text_NotebookFirstPage::
	.string "Vamos ver o caderno.\p"
	.string "Primeira página…\p"
	.string "POKé BALLS servem para capturar\n"
	.string "POKéMON.\p"
	.string "Você pode levar até seis na equipe.\p"
	.string "Quem cria POKéMON e batalha com eles se\n"
	.string "chama TREINADOR.$"

ViridianCity_School_Text_NotebookSecondPage::
	.string "Segunda página…\p"
	.string "É difícil capturar um POKéMON saudável,\n"
	.string "então enfraqueça-o antes.\p"
	.string "Veneno, queimadura e outros problemas\n"
	.string "ajudam a enfraquecer.$"

ViridianCity_School_Text_NotebookThirdPage::
	.string "Terceira página…\p"
	.string "TREINADORES procuram outros para\n"
	.string "batalhar.\p"
	.string "Para eles, o gosto da vitória é doce.\p"
	.string "Nos GINÁSIOS POKéMON, há batalhas o\n"
	.string "tempo todo.$"

ViridianCity_School_Text_NotebookFourthPage::
	.string "Quarta página…\p"
	.string "O maior objetivo de todo TREINADOR é\n"
	.string "simples:\p"
	.string "derrotar os oito LÍDERES DE GINÁSIO.\p"
	.string "Assim, ganha-se o direito de enfrentar…\p"
	.string "A ELITE DOS QUATRO da LIGA POKéMON!$"

ViridianCity_School_Text_TurnThePage::
	.string "Virar a página?$"

ViridianCity_School_Text_HeyDontLookAtMyNotes::
	.string "MENINA: Ei! Não olhe as minhas\n"
	.string "anotações!$"

ViridianCity_School_Text_BlackboardListsStatusProblems::
	.string "O quadro mostra os problemas de STATUS\n"
	.string "que afetam os POKéMON.$"

ViridianCity_School_Text_ReadWhichTopic::
	.string "Sobre qual assunto quer ler?$"

ViridianCity_School_Text_ExplainSleep::
	.string "Um POKéMON que dorme não pode atacar.\p"
	.string "Ele continua dormindo mesmo depois da\n"
	.string "batalha.\p"
	.string "Use AWAKENING para acordá-lo.$"

ViridianCity_School_Text_ExplainBurn::
	.string "A queimadura reduz o ATAQUE e tira HP\n"
	.string "aos poucos.\p"
	.string "Ela continua depois da batalha. Use\n"
	.string "BURN HEAL para curar.$"

ViridianCity_School_Text_ExplainPoison::
	.string "Um POKéMON envenenado perde HP sem\n"
	.string "parar.\p"
	.string "O veneno continua depois da batalha.\n"
	.string "Use ANTIDOTE para curar!$"

ViridianCity_School_Text_ExplainFreeze::
	.string "Um POKéMON congelado não consegue se\n"
	.string "mexer.\p"
	.string "Ele continua congelado mesmo depois da\n"
	.string "batalha.\p"
	.string "Use ICE HEAL para descongelá-lo.$"

ViridianCity_School_Text_ExplainParalysis::
	.string "A paralisia reduz a VELOCIDADE e pode\n"
	.string "impedir o POKéMON de agir.\p"
	.string "Ela continua depois da batalha. Use\n"
	.string "PARLYZ HEAL para tratar.$"

