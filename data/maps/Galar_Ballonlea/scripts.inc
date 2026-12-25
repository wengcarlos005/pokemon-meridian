Galar_Ballonlea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Ballonlea_OnTransition
	.byte 0

Galar_Ballonlea_OnTransition::
	call Galar_Ballonlea_ShowOpalBede
	end

Galar_Ballonlea_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign1::
	msgbox Galar_Ballonlea_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign1_Text::
	.string "BALLONLEA\p"
	.string "Aqui a noite é cor-de-rosa.$"

Galar_Ballonlea_EventScript_Sign2::
	msgbox Galar_Ballonlea_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Ballonlea_EventScript_Sign2_Text::
	.string "GINÁSIO DE BALLONLEA\p"
	.string "LÍDER: OPAL\p"
	.string "Setenta anos de palco!$"

Galar_Ballonlea_EventScript_Npc1::
	msgbox Galar_Ballonlea_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Ballonlea_EventScript_Npc1_Text::
	.string "A OPAL faz perguntas no meio da\n"
	.string "batalha. Diga que ela parece jovem!$"

Galar_Ballonlea_EventScript_Npc2::
	msgbox Galar_Ballonlea_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Ballonlea_EventScript_Npc2_Text::
	.string "Pinto só de cor-de-rosa. O resto é a\n"
	.string "floresta que decide.$"

Galar_Ballonlea_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PONYTA_GALAR, CRY_MODE_NORMAL
	msgbox Galar_Ballonlea_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Ballonlea_EventScript_Pet1_Text::
	.string "Hiii! (A crina muda de cor.)$"

Galar_Ballonlea_ShowOpalBede::
	goto_if_set FLAG_GALAR_TALE_OPALBEDE, Galar_Ballonlea_HideOpalBede
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Galar_Ballonlea_HideOpalBede
	clearflag FLAG_TEMP_14
	return

Galar_Ballonlea_HideOpalBede::
	setflag FLAG_TEMP_14
	return

Galar_Ballonlea_EventScript_TaleOpalBede::
	lock
	faceplayer
	msgbox Galar_Ballonlea_EventScript_TaleOpalBede_Text, MSGBOX_DEFAULT
	giveitem ITEM_PIXIE_PLATE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_STRAWBERRY_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_LOVE_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_CLOVER_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_FLOWER_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_STAR_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_RIBBON_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Ballonlea_EventScript_TaleOpalBede_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_OPALBEDE
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Ballonlea_EventScript_TaleOpalBede_Text::
	.string "OPAL: Estou velha, meu bem. Procuro há\n"
	.string "anos quem fique com o meu GINÁSIO.\l"
	.string "Alguém ROSA. Muito ROSA.\p"
	.string "Aquele menino emburrado ali... Ele é\n"
	.string "torto, é orgulhoso, é ROSA! Ele serve!\p"
	.string "BEDE: Q-quem? Eu? Me solta, velha!$"

Galar_Ballonlea_EventScript_TaleOpalBede_After::
	.string "OPAL: Ele vai me agradecer daqui a\n"
	.string "quarenta anos. Todos agradecem.$"

