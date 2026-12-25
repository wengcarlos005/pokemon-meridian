CeladonCity_Restaurant_Frlg_MapScripts::
	.byte 0

CeladonCity_Restaurant_EventScript_Chef::
	msgbox CeladonCity_Restaurant_Text_TakingBreakRightNow, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_Woman::
	msgbox CeladonCity_Restaurant_Text_OftenGoToDrugstore, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_CoinCaseMan::
	lock
	faceplayer
	goto_if_set FLAG_GOT_COIN_CASE, CeladonCity_Restaurant_EventScript_AlreadyGotCoinCase
	msgbox CeladonCity_Restaurant_Text_TakeThisImBusted
	checkitemspace ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Restaurant_EventScript_NoRoomForCoinCase
	giveitem_msg CeladonCity_Restaurant_Text_ReceivedCoinCaseFromMan, ITEM_COIN_CASE
	setflag FLAG_GOT_COIN_CASE
	release
	end

CeladonCity_Restaurant_EventScript_NoRoomForCoinCase::
	msgbox CeladonCity_Restaurant_Text_MakeRoomForThis
	release
	end

CeladonCity_Restaurant_EventScript_AlreadyGotCoinCase::
	msgbox CeladonCity_Restaurant_Text_ThoughtIdWinItBack
	release
	end

CeladonCity_Restaurant_EventScript_WorkerM::
	msgbox CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_FatMan::
	msgbox CeladonCity_Restaurant_Text_ManLostItAllAtSlots, MSGBOX_NPC
	end

CeladonCity_Restaurant_Text_TakingBreakRightNow::
	.string "Oi!\p"
	.string "Desculpe, mas estamos no intervalo.$"

CeladonCity_Restaurant_Text_OftenGoToDrugstore::
	.string "Meus POKéMON são fracos, então vivo\n"
	.string "indo à FARMÁCIA.$"

CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner::
	.string "Psiu! Ouvi dizer que há um porão embaixo\n"
	.string "do CASSINO.$"

CeladonCity_Restaurant_Text_ManLostItAllAtSlots::
	.string "Nhac…\p"
	.string "O homem daquela mesa perdeu tudo nos\n"
	.string "caça-níqueis.$"

CeladonCity_Restaurant_Text_TakeThisImBusted::
	.string "Pode rir! Estou sem um tostão!\p"
	.string "Chega de caça-níqueis! Vou tomar\n"
	.string "jeito!\p"
	.string "Tome! Não vou mais precisar disto!$"

CeladonCity_Restaurant_Text_ReceivedCoinCaseFromMan::
	.string "{PLAYER} recebeu um COIN CASE do homem.$"

CeladonCity_Restaurant_Text_MakeRoomForThis::
	.string "Abra espaço para isto!$"

CeladonCity_Restaurant_Text_ThoughtIdWinItBack::
	.string "Eu sempre achava que ia recuperar\n"
	.string "tudo…$"

