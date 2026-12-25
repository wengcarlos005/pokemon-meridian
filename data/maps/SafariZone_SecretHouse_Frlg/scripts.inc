SafariZone_SecretHouse_Frlg_MapScripts::
	.byte 0

SafariZone_SecretHouse_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM03, SafariZone_SecretHouse_EventScript_ExplainSurf
	msgbox SafariZone_SecretHouse_Text_CongratsYouveWon
	checkitemspace ITEM_HM03
	goto_if_eq VAR_RESULT, FALSE, SafariZone_SecretHouse_EventScript_NoRoomForHM03
	giveitem_msg SafariZone_SecretHouse_Text_ReceivedHM03FromAttendant, ITEM_HM03
	msgbox SafariZone_SecretHouse_Text_ExplainSurf
	setflag FLAG_GOT_HM03
	release
	end

SafariZone_SecretHouse_EventScript_NoRoomForHM03::
	msgbox SafariZone_SecretHouse_Text_DontHaveRoomForPrize
	release
	end

SafariZone_SecretHouse_EventScript_ExplainSurf::
	msgbox SafariZone_SecretHouse_Text_ExplainSurf
	release
	end

SafariZone_SecretHouse_Text_CongratsYouveWon::
	.string "Ah! Finalmente!\p"
	.string "Você é a primeira pessoa a chegar à\n"
	.string "CASA SECRETA!\p"
	.string "Fiz uma promoção de inauguração,\p"
	.string "mas já temia que ninguém ganhasse o\n"
	.string "prêmio.\p"
	.string "Parabéns! Você ganhou!$"

SafariZone_SecretHouse_Text_ReceivedHM03FromAttendant::
	.string "{PLAYER} recebeu o HM03 do atendente!$"

SafariZone_SecretHouse_Text_ExplainSurf::
	.string "O HM03 é SURF.\p"
	.string "Com ele, os POKéMON levam você pela\n"
	.string "água.\p"
	.string "E este HM não se gasta: use quantas\n"
	.string "vezes quiser.\p"
	.string "Que sorte ganhar este prêmio fabuloso!$"

SafariZone_SecretHouse_Text_DontHaveRoomForPrize::
	.string "Você não tem espaço para este prêmio\n"
	.string "fabuloso!$"

