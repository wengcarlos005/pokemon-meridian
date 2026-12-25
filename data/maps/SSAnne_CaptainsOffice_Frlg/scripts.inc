SSAnne_CaptainsOffice_Frlg_MapScripts::
	.byte 0

SSAnne_CaptainsOffice_EventScript_Captain::
	lock
	goto_if_set FLAG_GOT_HM01, SSAnne_CaptainsOffice_EventScript_AlreadyGotCut
	msgbox SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick
	textcolor NPC_TEXT_COLOR_NEUTRAL
	message SSAnne_CaptainsOffice_Text_RubbedCaptainsBack
	waitmessage
	playfanfare MUS_HEAL
	waitfanfare
	call EventScript_RestorePrevTextColor
	delay 50
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SSAnne_CaptainsOffice_Text_ThankYouHaveHMForCut
	giveitem_msg SSAnne_CaptainsOffice_Text_ObtainedHM01FromCaptain, ITEM_HM01, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox SSAnne_CaptainsOffice_Text_ExplainCut
	setflag FLAG_GOT_HM01
	setvar VAR_MAP_SCENE_VERMILION_CITY, 1
	release
	end

@ Unused
SSAnne_CaptainsOffice_EventScript_NoRoomForCut::
	msgbox SSAnne_CaptainsOffice_Text_YouHaveNoRoomForThis
	closemessage
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SSAnne_CaptainsOffice_EventScript_AlreadyGotCut::
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SSAnne_CaptainsOffice_Text_SSAnneWillSetSailSoon
	release
	end

SSAnne_CaptainsOffice_EventScript_TrashCan::
	msgbox SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_EventScript_Book::
	msgbox SSAnne_CaptainsOffice_Text_HowToConquerSeasickness, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick::
	.string "CAPITÃO: Uuurgh… Estou péssimo… Urp!\n"
	.string "Que enjoo…$"

SSAnne_CaptainsOffice_Text_RubbedCaptainsBack::
	.string "{PLAYER} fez massagem nas costas do\n"
	.string "CAPITÃO!\p"
	.string "Esfrega, esfrega… Esfrega, esfrega…$"

SSAnne_CaptainsOffice_Text_ThankYouHaveHMForCut::
	.string "CAPITÃO: Ufa! Agradeço! Já estou bem\n"
	.string "melhor.\p"
	.string "Quer ver a minha técnica secreta de\n"
	.string "CUT?\p"
	.string "Eu mostraria o meu precioso CUT se não\n"
	.string "estivesse tão mal…\p"
	.string "Já sei! Fique com isto! Esta MÁQUINA\n"
	.string "OCULTA!\p"
	.string "Ensine CUT ao seu POKéMON e veja o\n"
	.string "corte quando quiser!$"

SSAnne_CaptainsOffice_Text_ObtainedHM01FromCaptain::
	.string "{PLAYER} recebeu a HM01 do CAPITÃO!$"

SSAnne_CaptainsOffice_Text_ExplainCut::
	.string "Com CUT, dá para cortar árvores\n"
	.string "pequenas.\p"
	.string "Que tal testar nas árvores perto de\n"
	.string "VERMILION CITY?$"

SSAnne_CaptainsOffice_Text_SSAnneWillSetSailSoon::
	.string "CAPITÃO: …Ufa!\p"
	.string "Agora que o enjoo passou, acho que está\n"
	.string "na hora.\p"
	.string "O S.S. ANNE vai zarpar em breve!\p"
	.string "Adeus, até a nossa volta a VERMILION\n"
	.string "CITY!$"

SSAnne_CaptainsOffice_Text_YouHaveNoRoomForThis::
	.string "Ah, não! Você não tem espaço para isto!$"

SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked::
	.string "Eca! Melhor não ter olhado!$"

SSAnne_CaptainsOffice_Text_HowToConquerSeasickness::
	.string "Como Vencer o Enjoo no Mar… O CAPITÃO\n"
	.string "está lendo isto!$"

