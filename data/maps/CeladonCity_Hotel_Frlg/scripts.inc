CeladonCity_Hotel_Frlg_MapScripts::
	.byte 0

CeladonCity_Hotel_EventScript_Receptionist::
	msgbox CeladonCity_Hotel_Text_ThisHotelIsForPeople, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_Beauty::
	msgbox CeladonCity_Hotel_Text_OnVacationWithBrotherAndBoyfriend, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_BeautyBoyfriend::
	msgbox CeladonCity_Hotel_Text_WhyDidSheBringBrother, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_BeautyBrother::
	msgbox CeladonCity_Hotel_Text_SisBroughtMeOnVacation, MSGBOX_NPC
	end

CeladonCity_Hotel_Text_ThisHotelIsForPeople::
	.string "POKéMON? Não, este é um hotel para\n"
	.string "pessoas.\p"
	.string "Infelizmente, estamos lotados.$"

CeladonCity_Hotel_Text_OnVacationWithBrotherAndBoyfriend::
	.string "Estou de férias com meu irmão e meu\n"
	.string "namorado.\p"
	.string "CELADON é uma cidade tão bonita!$"

CeladonCity_Hotel_Text_WhyDidSheBringBrother::
	.string "Por quê? Por que ela trouxe o irmão?$"

CeladonCity_Hotel_Text_SisBroughtMeOnVacation::
	.string "Uhul! Estou de férias! Minha irmã me\n"
	.string "trouxe! Demais!$"

