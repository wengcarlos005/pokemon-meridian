VermilionCity_House3_Frlg_MapScripts::
	.byte 0

VermilionCity_House3_EventScript_Boy::
	msgbox VermilionCity_House3_Text_PidgeyFlyLetterToSaffron, MSGBOX_NPC
	end

VermilionCity_House3_EventScript_Lass::
	msgbox VermilionCity_House3_Text_SendMyPidgeyToUnionRoom, MSGBOX_NPC
	end

VermilionCity_House3_EventScript_Pidgey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIDGEY, CRY_MODE_NORMAL
	msgbox VermilionCity_House3_Text_Pidgey
	waitmoncry
	release
	end

VermilionCity_House3_EventScript_Letter::
	msgbox VermilionCity_House3_Text_DearPippiLetter, MSGBOX_SIGN
	end

VermilionCity_House3_Text_PidgeyFlyLetterToSaffron::
	.string "Estou mandando o meu PIDGEY levar uma\n"
	.string "carta a SAFFRON, no norte.$"

VermilionCity_House3_Text_Pidgey::
	.string "PIDGEY: Kurukkoo!$"

VermilionCity_House3_Text_DearPippiLetter::
	.string "PIPPI, espero ver você em breve.\p"
	.string "Ouvi dizer que SAFFRON está com\n"
	.string "problemas com a EQUIPE ROCKET.\p"
	.string "VERMILION parece segura.$"

VermilionCity_House3_Text_SendMyPidgeyToUnionRoom::
	.string "Quero trocar CARTAS com todo tipo de\n"
	.string "gente.\p"
	.string "Mando o meu PIDGEY a uma UNION ROOM\n"
	.string "para trocá-las por mim.$"

