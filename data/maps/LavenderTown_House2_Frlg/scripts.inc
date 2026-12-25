LavenderTown_House2_Frlg_MapScripts::
	.byte 0

LavenderTown_House2_EventScript_NameRater::
	lock
	faceplayer
	msgbox LavenderTown_House2_Text_WantMeToRateNicknames, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LavenderTown_House2_EventScript_ChooseMon
	goto_if_eq VAR_RESULT, NO, LavenderTown_House2_EventScript_DontRateNickname
	end

LavenderTown_House2_EventScript_ChooseMon::
	msgbox LavenderTown_House2_Text_CritiqueWhichMonsNickname
	special ChoosePartyMon
	goto_if_lt VAR_0x8004, PARTY_SIZE, LavenderTown_House2_EventScript_CheckCanRateMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, LavenderTown_House2_EventScript_DontRateNickname
	end

LavenderTown_House2_EventScript_DontRateNickname::
	msgbox LavenderTown_House2_Text_ISeeComeVisitAgain
	release
	end

LavenderTown_House2_EventScript_CheckCanRateMon::
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, LavenderTown_House2_EventScript_CantNicknameEgg
	special BufferMonNickname
	special IsMonOTIDNotPlayers
	goto_if_eq VAR_RESULT, TRUE, LavenderTown_House2_EventScript_CantNicknameTradeMon
	specialvar VAR_RESULT, MonOTNameNotPlayer
	special BufferMonNickname
	goto_if_eq VAR_RESULT, TRUE, LavenderTown_House2_EventScript_CantNicknameTradeMon
	msgbox LavenderTown_House2_Text_GiveItANicerName, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LavenderTown_House2_EventScript_ChooseNewNickname
	goto_if_eq VAR_RESULT, NO, LavenderTown_House2_EventScript_DontRateNickname
	end

LavenderTown_House2_EventScript_CantNicknameEgg::
	msgbox LavenderTown_House2_Text_ThatIsMerelyAnEgg
	release
	end

LavenderTown_House2_EventScript_CantNicknameTradeMon::
	msgbox LavenderTown_House2_Text_TrulyImpeccableName
	release
	end

LavenderTown_House2_EventScript_ChooseNewNickname::
	msgbox LavenderTown_House2_Text_WhatShallNewNicknameBe
	call Common_EventScript_NameReceivedPartyMon
	specialvar VAR_RESULT, TryPutNameRaterShowOnTheAir
	special BufferMonNickname
	goto_if_eq VAR_RESULT, TRUE, LavenderTown_House2_EventScript_ChoseNewNickname
	msgbox LavenderTown_House2_Text_FromNowOnShallBeKnownAsSameName
	release
	end

LavenderTown_House2_EventScript_ChoseNewNickname::
	msgbox LavenderTown_House2_Text_FromNowOnShallBeKnownAsName
	release
	end

LavenderTown_House2_Text_WantMeToRateNicknames::
	.string "Olá, olá! Sou o AVALIADOR DE NOMES\n"
	.string "oficial!\p"
	.string "Quer que eu avalie os apelidos dos seus\n"
	.string "POKéMON?$"

LavenderTown_House2_Text_CritiqueWhichMonsNickname::
	.string "O apelido de qual POKéMON devo avaliar?$"

LavenderTown_House2_Text_GiveItANicerName::
	.string "{STR_VAR_1}, é? É um apelido decente!\p"
	.string "Mas quer que eu dê um nome melhor?\p"
	.string "Que tal?$"

LavenderTown_House2_Text_WhatShallNewNicknameBe::
	.string "Ah, ótimo. Então, qual será o novo\n"
	.string "apelido?$"

LavenderTown_House2_Text_FromNowOnShallBeKnownAsName::
	.string "Pronto! De agora em diante, este\n"
	.string "POKéMON se chama {STR_VAR_1}!\p"
	.string "É um nome melhor que o de antes! Que\n"
	.string "sorte a sua!$"

LavenderTown_House2_Text_ISeeComeVisitAgain::
	.string "Entendo. Volte sempre.$"

LavenderTown_House2_Text_FromNowOnShallBeKnownAsSameName::
	.string "Pronto! De agora em diante, este\n"
	.string "POKéMON se chama {STR_VAR_1}!\p"
	.string "Parece igual a antes, mas é muito\n"
	.string "superior!\p"
	.string "Que sorte a sua!$"

LavenderTown_House2_Text_TrulyImpeccableName::
	.string "{STR_VAR_1}, é? É um nome\n"
	.string "verdadeiramente impecável!\p"
	.string "Cuide bem de {STR_VAR_1}!$"

LavenderTown_House2_Text_ThatIsMerelyAnEgg::
	.string "Ora, ora. Isso é apenas um OVO!$"

