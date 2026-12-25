SSAnne_1F_Room3_Frlg_MapScripts::
	.byte 0

SSAnne_1F_Room3_EventScript_LittleGirl::
	msgbox SSAnne_1F_Room3_Text_AlwaysTravelWithWigglytuff, MSGBOX_NPC
	end

SSAnne_1F_Room3_EventScript_BaldingMan::
	msgbox SSAnne_1F_Room3_Text_CruiseIsElegantAndCozy, MSGBOX_NPC
	end

SSAnne_1F_Room3_EventScript_Wigglytuff::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WIGGLYTUFF, CRY_MODE_NORMAL
	msgbox SSAnne_1F_Room3_Text_Wigglytuff
	waitmoncry
	release
	end

SSAnne_1F_Room3_Text_CruiseIsElegantAndCozy::
	.string "Um cruzeiro pelo mundo é tão elegante e\n"
	.string "tão aconchegante!$"

SSAnne_1F_Room3_Text_AlwaysTravelWithWigglytuff::
	.string "Sempre viajo com WIGGLYTUFF. Nunca\n"
	.string "saio de casa sem ele.$"

SSAnne_1F_Room3_Text_Wigglytuff::
	.string "WIGGLYTUFF: Puup pupuu!$"

