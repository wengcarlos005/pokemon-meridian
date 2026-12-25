Unova_Liga_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Liga_OnTransition
	.byte 0

Unova_Liga_OnTransition::
	call Unova_Liga_ShowCasteloN
	end

Unova_Liga_EventScript_Sign1::
	msgbox Unova_Liga_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Liga_EventScript_Sign1_Text::
	.string "LIGA POKéMON DE UNOVA\p"
	.string "Verdade ou ideais? Traga os dois.$"

Unova_Liga_EventScript_Npc1::
	msgbox Unova_Liga_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Liga_EventScript_Npc1_Text::
	.string "O ALDER cochila entre as lutas. Não se\n"
	.string "engane com o ronco.$"

Unova_Liga_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BRAVIARY, CRY_MODE_NORMAL
	msgbox Unova_Liga_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Liga_EventScript_Pet1_Text::
	.string "Braaa!$"

Unova_Liga_ShowCasteloN::
	goto_if_unset FLAG_UNOVA_TALE_CHERENFINAL, Unova_Liga_HideCasteloN
	goto_if_unset FLAG_UNOVA_TALE_PEDRACLARA, Unova_Liga_HideCasteloN
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Unova_Liga_HideCasteloN
	clearflag FLAG_TEMP_14
	return

Unova_Liga_HideCasteloN::
	setflag FLAG_TEMP_14
	return

Unova_Liga_EventScript_TaleCasteloN::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_TALE_CASTELON, Unova_Liga_EventScript_TaleCasteloN_Done
	msgbox Unova_Liga_EventScript_TaleCasteloN_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Unova_Liga_EventScript_TaleCasteloN_Go
Unova_Liga_EventScript_TaleCasteloN_Done::
	msgbox Unova_Liga_EventScript_TaleCasteloN_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Unova_Liga_EventScript_TaleCasteloN_Go::
	closemessage
	setdynamicwarp MAP_UNOVA_LIGA, 9, 11
	warp MAP_UNOVA_LIGA_CASTELO_N, 6, 15
	waitstate
	release
	end

Unova_Liga_EventScript_TaleCasteloN_Text::
	.string "CHEREN: Olhe! Um castelo inteiro saiu do\n"
	.string "chão e abraçou a LIGA!\p"
	.string "Os SETE SÁBIOS estão na porta, e a\n"
	.string "BIANCA trouxe todos os LÍDERES para\l"
	.string "segurar os soldados.\p"
	.string "A PEDRA CLARA está tremendo. Vamos\n"
	.string "entrar?$"

Unova_Liga_EventScript_TaleCasteloN_Again::
	.string "CHEREN: Quer voltar ao salão do\n"
	.string "castelo?$"

