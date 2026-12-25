AbandonedShip_Corridors_1F_MapScripts::
	.byte 0

AbandonedShip_Corridors_1F_EventScript_Youngster::
	msgbox AbandonedShip_Corridors_1F_Text_IsntItFunHere, MSGBOX_NPC
	end

AbandonedShip_Corridors_1F_EventScript_Charlie::
	trainerbattle_single TRAINER_CHARLIE, AbandonedShip_Corridors_1F_Text_CharlieIntro, AbandonedShip_Corridors_1F_Text_CharlieDefeat
	msgbox AbandonedShip_Corridors_1F_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_Text_CharlieIntro:
	.string "Qual é a graça de eu ter uma boia dentro\n"
	.string "do navio?$"

AbandonedShip_Corridors_1F_Text_CharlieDefeat:
	.string "Uou, você acabou comigo!$"

AbandonedShip_Corridors_1F_Text_CharliePostBattle:
	.string "Não é fácil lançar POKé BOLAS agarrado\n"
	.string "a uma boia!$"

AbandonedShip_Corridors_1F_Text_IsntItFunHere:
	.string "Não é divertido aqui? Só de estar aqui\n"
	.string "já me empolgo!$"
