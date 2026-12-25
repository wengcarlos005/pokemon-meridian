SaffronCity_House_Frlg_MapScripts::
	.byte 0

SaffronCity_House_EventScript_Lass::
	msgbox SaffronCity_House_Text_DontLookAtMyLetter, MSGBOX_NPC
	end

SaffronCity_House_EventScript_Youngster::
	msgbox SaffronCity_House_Text_GettingCopycatPokeDoll, MSGBOX_NPC
	end

SaffronCity_House_EventScript_Pidgey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIDGEY, CRY_MODE_NORMAL
	msgbox SaffronCity_House_Text_Pidgey
	waitmoncry
	release
	end

SaffronCity_House_EventScript_Letter::
	msgbox SaffronCity_House_Text_ExplainPPUp, MSGBOX_SIGN
	end

SaffronCity_House_Text_DontLookAtMyLetter::
	.string "…Obrigado por escrever. Espero ver você\n"
	.string "em breve!\p"
	.string "…Ei! Não leia a minha carta!$"

SaffronCity_House_Text_Pidgey::
	.string "PIDGEY: Kurukkoo!$"

SaffronCity_House_Text_GettingCopycatPokeDoll::
	.string "A IMITADORA é uma graça! Vou dar um\n"
	.string "POKé DOLL a ela.$"

SaffronCity_House_Text_ExplainPPUp::
	.string "Ganhei um PP UP de presente.\p"
	.string "Ele aumenta os PP de um golpe.\p"
	.string "Vou usar num golpe forte que tenha\n"
	.string "poucos PP.$"

