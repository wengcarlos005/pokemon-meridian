SlateportCity_SternsShipyard_1F_MapScripts::
	.byte 0

SlateportCity_SternsShipyard_1F_EventScript_Dock::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_SternsShipyard_1F_EventScript_FerryReady
	goto_if_set FLAG_BADGE07_GET, SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran
	goto_if_set FLAG_DOCK_REJECTED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_GoFindStern
	msgbox SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails, MSGBOX_DEFAULT
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_DOCK_REJECTED_DEVON_GOODS
	setflag FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_FerryReady::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_FerryIsReady, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_GoFindStern::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist1::
	msgbox SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist2::
	msgbox SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Briney::
	msgbox SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails:
	.string "Hum… Se isto vai aqui e aquilo vai ali…\p"
	.string "Então onde vai esta coisa? E aquele\n"
	.string "troço ali?\p"
	.string "Aaargh! Não entendo nada disto!$"

SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern:
	.string "Hm? Oi, eu sou o DOCK.\p"
	.string "O CAPITÃO STERN me contratou para\n"
	.string "projetar uma balsa.\p"
	.string "Oh! Isso aí… São as PEÇAS DEVON?\p"
	.string "Mas, hmm… Assim não dá…\p"
	.string "O CAPITÃO STERN saiu. Disse que tinha\n"
	.string "um trabalho a fazer.\p"
	.string "Pode encontrar o CAPITÃO STERN e\n"
	.string "entregar isso a ele?$"

SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern:
	.string "DOCK: Aonde será que o CAPITÃO STERN\n"
	.string "foi?\p"
	.string "Pode encontrá-lo e entregar esse\n"
	.string "pacote a ele?$"

SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran:
	.string "DOCK: Construir navios é uma arte.\p"
	.string "Muita coisa não se descobre só com\n"
	.string "cálculos.\p"
	.string "Eu bem que precisava dos conselhos de\n"
	.string "um veterano do mar…$"

SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs:
	.string "DOCK: Oi! O SR. BRINEY veio nos dar uma\n"
	.string "mão.\p"
	.string "Graças ao velho marinheiro, a balsa vai\n"
	.string "tomando forma.$"

SlateportCity_SternsShipyard_1F_Text_FerryIsReady:
	.string "DOCK: A balsa enfim está pronta!\p"
	.string "O novo S.S. TIDAL é uma maravilha da\n"
	.string "tecnologia!\p"
	.string "Mas sinto que podemos fazer algo ainda\n"
	.string "melhor.\p"
	.string "Sabe, a tecnologia nunca para de\n"
	.string "avançar.$"

SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock:
	.string "SR. BRINEY: Ah, {PLAYER}! Há quanto\n"
	.string "tempo!\p"
	.string "Desde que conheci você, este velho lobo\n"
	.string "do mar anda animado!\p"
	.string "Então decidi ajudar o DOCK a fazer uma\n"
	.string "balsa.\p"
	.string "Afinal, uma balsa pode levar muita\n"
	.string "gente.\p"
	.string "Mas, sabe, esse DOCK é mesmo especial.\p"
	.string "Com o talento dele e a minha\n"
	.string "experiência, vamos construir um grande\l"
	.string "navio!$"

SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing:
	.string "As estações, o tempo, a posição da lua\n"
	.string "no céu…\p"
	.string "Tudo isso muda a expressão do mar.\p"
	.string "Isso mesmo! O mar é como um ser vivo!$"

SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily:
	.string "Fico enjoado no mar com muita\n"
	.string "facilidade. Então ajudo aqui.$"

