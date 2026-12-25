Hisui_Neve_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Neve_OnTransition
	.byte 0

Hisui_Neve_OnTransition::
	call Hisui_Neve_ShowExilio
	end

Hisui_Neve_EventScript_Sign1::
	msgbox Hisui_Neve_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Neve_EventScript_Sign1_Text::
	.string "ACAMPAMENTO DO CLÃ PÉROLA\p"
	.string "O espaço é infinito.$"

Hisui_Neve_EventScript_Sign2::
	msgbox Hisui_Neve_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Neve_EventScript_Sign2_Text::
	.string "ARENA DO ICEBERG\p"
	.string "GUARDIÃO: GAERIC\p"
	.string "Sem camisa a menos vinte!$"

Hisui_Neve_EventScript_Npc1::
	msgbox Hisui_Neve_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Neve_EventScript_Npc1_Text::
	.string "A nossa chefe IRIDA tem um GLACEON e\n"
	.string "um sonho: conversar com o ADAMAN sem\l"
	.string "brigar.$"

Hisui_Neve_EventScript_Npc2::
	msgbox Hisui_Neve_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Neve_EventScript_Npc2_Text::
	.string "O GAERIC disse que o frio é um amigo que\n"
	.string "grita.$"

Hisui_Neve_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BRAVIARY_HISUI, CRY_MODE_NORMAL
	msgbox Hisui_Neve_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Neve_EventScript_Pet1_Text::
	.string "Braaaaa! (O chão treme.)$"

Hisui_Neve_ShowExilio::
	goto_if_set FLAG_HISUI_TALE_EXILIO, Hisui_Neve_HideExilio
	goto_if_unset FLAG_HISUI_TALE_AVALUGG, Hisui_Neve_HideExilio
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Hisui_Neve_HideExilio
	clearflag FLAG_TEMP_14
	return

Hisui_Neve_HideExilio::
	setflag FLAG_TEMP_14
	return

Hisui_Neve_EventScript_TaleExilio::
	lock
	faceplayer
	msgbox Hisui_Neve_EventScript_TaleExilio_Text, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
	msgbox Hisui_Neve_EventScript_TaleExilio_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_EXILIO
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Neve_EventScript_TaleExilio_Text::
	.string "COGITA: O céu ficou vermelho, e a vila\n"
	.string "culpou quem? Quem caiu dele, é claro. Os\l"
	.string "medrosos sempre culpam a chuva pelo\l"
	.string "guarda-chuva.\p"
	.string "Três espíritos moram em três lagos. Com\n"
	.string "a prova de cada um faz-se a CORRENTE\l"
	.string "VERMELHA, que prende até um deus.\p"
	.string "O VOLO já pediu a eles por você. Que\n"
	.string "rapaz prestativo, não? Prestativo\l"
	.string "demais.$"

Hisui_Neve_EventScript_TaleExilio_After::
	.string "COGITA: Leve a corrente ao topo do\n"
	.string "CORONET quando a vila voltar a confiar\l"
	.string "em você.$"

