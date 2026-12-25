GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Ei, você. Fica muito escuro ali na\n"
	.string "frente. Vai ser difícil explorar.\p"
	.string "Aquele cara que passou antes… Acho que\n"
	.string "era STEVEN.\p"
	.string "Ele sabia usar FLASH, então deve estar\n"
	.string "bem, mas…\p"
	.string "Nosso lema de MONTANHISTAS é ajudar\n"
	.string "quem encontramos.\p"
	.string "Tome, vou passar isto para você.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Ensine o golpe FLASH a um POKéMON e\n"
	.string "use-o.\p"
	.string "Ele ilumina até a escuridão das\n"
	.string "cavernas.\p"
	.string "Mas, para usá-lo, você precisa da\n"
	.string "INSÍGNIA do GINÁSIO de DEWFORD.$"

