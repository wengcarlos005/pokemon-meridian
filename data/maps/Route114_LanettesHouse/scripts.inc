Route114_LanettesHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_LanettesHouse_OnTransition
	.byte 0

Route114_LanettesHouse_OnTransition:
	setflag FLAG_LANDMARK_LANETTES_HOUSE
	end

Route114_LanettesHouse_EventScript_Lanette::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_DOLL_LANETTE, Route114_LanettesHouse_EventScript_OfferAdvice
	setflag FLAG_SYS_PC_LANETTE
	msgbox Route114_LanettesHouse_Text_EverythingClutteredKeepThis, MSGBOX_DEFAULT
	givedecoration DECOR_LOTAD_DOLL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowNoRoomForDecor
	setflag FLAG_RECEIVED_DOLL_LANETTE
	release
	end

Route114_LanettesHouse_EventScript_OfferAdvice::
	msgbox Route114_LanettesHouse_Text_OrganizeYourBoxes, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Notebook::
	lockall
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage2
	msgbox Route114_LanettesHouse_Text_ClosedTheNotebook, MSGBOX_DEFAULT
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage2::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage2, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage3
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage3::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage3, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_PC::
	msgbox Route114_LanettesHouse_Text_EmailFromBill, MSGBOX_SIGN
	end

Route114_LanettesHouse_Text_EverythingClutteredKeepThis:
	.string "LANETTE: Oh! {PLAYER}!\p"
	.string "Desculpe a bagunça… Quando mergulho na\n"
	.string "pesquisa, fica tudo assim…\p"
	.string "Que vergonha… Guarde segredo em troca\n"
	.string "disto, por favor.$"

Route114_LanettesHouse_Text_OrganizeYourBoxes:
	.string "Posso dar uma dica sobre meu Sistema de\n"
	.string "Armazenamento POKéMON?\p"
	.string "Organize suas CAIXAS para saber quais\n"
	.string "POKéMON estão em cada uma.$"

Route114_LanettesHouse_Text_ResearchNotesPage1:
	.string "São as anotações da LANETTE. Falam das\n"
	.string "CAIXAS.\p"
	.string "Criar CAIXAS para 30 POKéMON cada.\p"
	.string "Cada TREINADOR poderá guardar 420\n"
	.string "POKéMON no sistema do PC.\p"
	.string "Continuar lendo?$"

Route114_LanettesHouse_Text_ResearchNotesPage2:
	.string "Incluir marcas para facilitar a\n"
	.string "organização dos POKéMON.\p"
	.string "O nome e o papel de parede de cada\n"
	.string "CAIXA poderão mudar, para agradar aos\l"
	.string "POKéMON guardados.\p"
	.string "Continuar lendo?$"

Route114_LanettesHouse_Text_ResearchNotesPage3:
	.string "Ao guardar um POKéMON, enviá-lo para a\n"
	.string "última CAIXA aberta.\p"
	.string "Se ela estiver cheia, o POKéMON vai para\n"
	.string "a CAIXA seguinte.\p"
	.string "Ou seja: abrir uma CAIXA faz dela o\n"
	.string "destino dos próximos POKéMON.$"

Route114_LanettesHouse_Text_ClosedTheNotebook:
	.string "{PLAYER} fechou o caderno.$"

Route114_LanettesHouse_Text_EmailFromBill:
	.string "Há um e-mail de alguém no PC.\p"
	.string "“… … … … … … …\p"
	.string "“Seu Sistema é mais prático que o meu.\p"
	.string "“Tem muitos recursos que o deixam\n"
	.string "divertido e útil.\p"
	.string "“Fico orgulhoso de ter participado da\n"
	.string "criação dele.\p"
	.string "“Espero que continue pesquisando.\p"
	.string "“De: BILL … … … … … … … …”$"

