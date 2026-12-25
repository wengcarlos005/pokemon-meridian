FuchsiaCity_House1_Frlg_MapScripts::
	.byte 0

FuchsiaCity_House1_EventScript_Woman::
	msgbox FuchsiaCity_House1_Text_WardenIsOldHasFalseTeeth, MSGBOX_NPC
	end

FuchsiaCity_House1_EventScript_OldMan::
	lock
	faceplayer
	famechecker FAMECHECKER_BILL, 2
	msgbox FuchsiaCity_House1_Text_BillIsMyGrandson
	release
	end

FuchsiaCity_House1_EventScript_LittleBoy::
	msgbox FuchsiaCity_House1_Text_BillFilesHisOwnMonData, MSGBOX_NPC
	end

FuchsiaCity_House1_Text_WardenIsOldHasFalseTeeth::
	.string "O GUARDA da SAFARI ZONE é idoso, mas\n"
	.string "continua bem ativo.\p"
	.string "Só que todos os dentes dele são falsos.$"

FuchsiaCity_House1_Text_BillIsMyGrandson::
	.string "Hum? Você conhece o BILL?\p"
	.string "Ele é meu neto!\p"
	.string "Sempre gostou de colecionar coisas,\n"
	.string "desde criança!$"

FuchsiaCity_House1_Text_BillFilesHisOwnMonData::
	.string "O BILL guarda os dados dos POKéMON\n"
	.string "dele no PC.\p"
	.string "Ele mostrou para você?$"

