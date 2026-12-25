SSAnne_1F_Room6_Frlg_MapScripts::
	.byte 0

SSAnne_1F_Room6_EventScript_Woman::
	lock
	faceplayer
	msgbox SSAnne_1F_Room6_Text_TakeAShortRest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SSAnne_1F_Room6_EventScript_DeclineHeal
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SSAnne_1F_Room6_Text_GladEveryoneIsRefreshed
	release
	end

SSAnne_1F_Room6_EventScript_DeclineHeal::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, SSAnne_1F_Room6_EventScript_DeclineHealMale
	msgbox SSAnne_1F_Room6_Text_SorryYouLookLikeMySister
	release
	end

SSAnne_1F_Room6_EventScript_DeclineHealMale::
	msgbox SSAnne_1F_Room6_Text_SorryYouLookLikeMyBrother
	release
	end

SSAnne_1F_Room6_Text_TakeAShortRest::
	.string "Você parece com cansaço. Quer\n"
	.string "descansar um pouco?$"

SSAnne_1F_Room6_Text_GladEveryoneIsRefreshed::
	.string "Que bom ver todo mundo descansado e\n"
	.string "animado.$"

SSAnne_1F_Room6_Text_SorryYouLookLikeMyBrother::
	.string "Ah, desculpe o exagero. Você se parece\n"
	.string "com o meu irmãozinho…$"

SSAnne_1F_Room6_Text_SorryYouLookLikeMySister::
	.string "Ah, desculpe o exagero. Você se parece\n"
	.string "com a minha irmãzinha…$"

