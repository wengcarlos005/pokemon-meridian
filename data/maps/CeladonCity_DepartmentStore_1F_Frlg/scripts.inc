CeladonCity_DepartmentStore_1F_Frlg_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_1F_EventScript_Receptionist::
	msgbox CeladonCity_DepartmentStore_1F_Text_WelcomeToDeptStore, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_1F_EventScript_LayoutSign::
	msgbox CeladonCity_DepartmentStore_1F_Text_FloorDescriptions, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_1F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_1F_Text_ServiceCounter, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_1F_Text_WelcomeToDeptStore::
	.string "Olá! Boas-vindas à LOJA DE\n"
	.string "DEPARTAMENTOS de CELADON.\p"
	.string "O quadro à direita mostra o que há em\n"
	.string "cada andar.$"

CeladonCity_DepartmentStore_1F_Text_FloorDescriptions::
	.string "1A: ATENDIMENTO\p"
	.string "2A: MERCADO DO TREINADOR\p"
	.string "3A: LOJA DE VIDEOGAMES\p"
	.string "4A: PRESENTES DO SÁBIO\p"
	.string "5A: FARMÁCIA\p"
	.string "TERRAÇO: MÁQUINAS DE BEBIDAS$"

CeladonCity_DepartmentStore_1F_Text_ServiceCounter::
	.string "1A: ATENDIMENTO$"

