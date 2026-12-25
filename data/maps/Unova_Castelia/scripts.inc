Unova_Castelia_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Castelia_OnTransition
	.byte 0

Unova_Castelia_OnTransition::
	call Unova_Castelia_ShowLiberdade
	end

Unova_Castelia_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign1::
	msgbox Unova_Castelia_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign1_Text::
	.string "CASTELIA\p"
	.string "A cidade que toca as nuvens.$"

Unova_Castelia_EventScript_Sign2::
	msgbox Unova_Castelia_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Castelia_EventScript_Sign2_Text::
	.string "GINÁSIO DE CASTELIA\p"
	.string "LÍDER: BURGH\p"
	.string "Artista de insetos premium!$"

Unova_Castelia_EventScript_GateN::
	msgbox Unova_Castelia_EventScript_GateN_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_GateN_Text::
	.string "PLASMA: Alto! Os POKéMON precisam ser\n"
	.string "libertados. Comece pelos seus!$"

Unova_Castelia_EventScript_Npc1::
	msgbox Unova_Castelia_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_Npc1_Text::
	.string "Com licença! Com licença! Estou\n"
	.string "atrasado! Com licença!$"

Unova_Castelia_EventScript_Npc2::
	msgbox Unova_Castelia_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Castelia_EventScript_Npc2_Text::
	.string "Homens de capuz entram naquele prédio\n"
	.string "e não saem. Deve ser uma reunião longa.$"

Unova_Castelia_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TRUBBISH, CRY_MODE_NORMAL
	msgbox Unova_Castelia_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Castelia_EventScript_Pet1_Text::
	.string "Trubb! (Fedidinho e feliz.)$"

Unova_Castelia_ShowLiberdade::
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Unova_Castelia_HideLiberdade
	clearflag FLAG_TEMP_14
	return

Unova_Castelia_HideLiberdade::
	setflag FLAG_TEMP_14
	return

Unova_Castelia_EventScript_TaleLiberdade::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_TALE_LIBERDADE, Unova_Castelia_EventScript_TaleLiberdade_Done
	msgbox Unova_Castelia_EventScript_TaleLiberdade_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Unova_Castelia_EventScript_TaleLiberdade_Go
Unova_Castelia_EventScript_TaleLiberdade_Done::
	msgbox Unova_Castelia_EventScript_TaleLiberdade_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Unova_Castelia_EventScript_TaleLiberdade_Go::
	closemessage
	setdynamicwarp MAP_UNOVA_CASTELIA, 26, 23
	warp MAP_UNOVA_CASTELIA_LIBERDADE, 4, 19
	waitstate
	release
	end

Unova_Castelia_EventScript_TaleLiberdade_Text::
	.string "O farol da ILHA LIBERDADE guarda um\n"
	.string "POKéMON que dá a vitória a quem ele\l"
	.string "escolhe.\p"
	.string "A EQUIPE PLASMA desembarcou lá hoje\n"
	.string "cedo! O meu barco está pronto. Você\l"
	.string "vem?$"

Unova_Castelia_EventScript_TaleLiberdade_Again::
	.string "Quer voltar à ILHA LIBERDADE?$"

Unova_Castelia_EventScript_TaleFossilTampa::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_TALE_FOSSILTAMPA, Unova_Castelia_EventScript_TaleFossilTampa_Done
	msgbox Unova_Castelia_EventScript_TaleFossilTampa_Text, MSGBOX_DEFAULT
	checkitem ITEM_COVER_FOSSIL, 1
	goto_if_eq VAR_RESULT, FALSE, Unova_Castelia_EventScript_TaleFossilTampa_Later
	msgbox Unova_Castelia_EventScript_TaleFossilTampa_Mid, MSGBOX_DEFAULT
	givemon SPECIES_TIRTOUGA, 420
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Unova_Castelia_EventScript_TaleFossilTampa_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_COVER_FOSSIL, 1
	setflag FLAG_UNOVA_TALE_FOSSILTAMPA
Unova_Castelia_EventScript_TaleFossilTampa_Done::
	msgbox Unova_Castelia_EventScript_TaleFossilTampa_After, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_EventScript_TaleFossilTampa_Later::
	msgbox Unova_Castelia_EventScript_TaleFossilTampa_LaterText, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_EventScript_TaleFossilTampa_Text::
	.string "Eu também restauro fósseis. Mais\n"
	.string "barato que o museu! Tem um FÓSSIL\l"
	.string "TAMPA?$"

Unova_Castelia_EventScript_TaleFossilTampa_Mid::
	.string "Isso! Gira a manivela... Mais um pouco...\n"
	.string "BZZZT!$"

Unova_Castelia_EventScript_TaleFossilTampa_LaterText::
	.string "Dizem que tem um enterrado na areia da\n"
	.string "ROTA 4.$"

Unova_Castelia_EventScript_TaleFossilTampa_After::
	.string "Uma tartaruga de cem milhões de anos. E\n"
	.string "ela ainda tem pressa.$"

Unova_Castelia_EventScript_TaleFossilTampa_Got0::
	.string "{PLAYER} recebeu TIRTOUGA!$"

