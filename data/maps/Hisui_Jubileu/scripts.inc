Hisui_Jubileu_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Jubileu_OnTransition
	.byte 0

Hisui_Jubileu_EventScript_Sign1::
	msgbox Hisui_Jubileu_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Jubileu_EventScript_Sign1_Text::
	.string "VILA JUBILEU\p"
	.string "Fundada há dois anos. Fique dentro da\n"
	.string "cerca!$"

Hisui_Jubileu_EventScript_Sign2::
	msgbox Hisui_Jubileu_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Jubileu_EventScript_Sign2_Text::
	.string "EQUIPE GALÁXIA\p"
	.string "Pesquisa, Segurança e muito medo.$"

Hisui_Jubileu_OnTransition::
	call Hisui_Jubileu_ShowCaiuDoCeu
	setflag FLAG_HISUI_STARTED
	setrespawn HEAL_LOCATION_HISUI_JUBILEU
	end

Hisui_Jubileu_EventScript_Npc1::
	msgbox Hisui_Jubileu_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Jubileu_EventScript_Npc1_Text::
	.string "Aqui vai nascer uma cidade grande, você\n"
	.string "vai ver. Eu já escolhi o meu terreno.$"

Hisui_Jubileu_EventScript_Npc2::
	msgbox Hisui_Jubileu_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Jubileu_EventScript_Npc2_Text::
	.string "Um BIDOOF comeu a cerca. A CERCA!$"

Hisui_Jubileu_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BIDOOF, CRY_MODE_NORMAL
	msgbox Hisui_Jubileu_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Jubileu_EventScript_Pet1_Text::
	.string "Bi. (Mastiga o portão.)$"

Hisui_Jubileu_ShowCaiuDoCeu::
	goto_if_set FLAG_HISUI_TALE_CAIUDOCEU, Hisui_Jubileu_HideCaiuDoCeu
	clearflag FLAG_TEMP_14
	return

Hisui_Jubileu_HideCaiuDoCeu::
	setflag FLAG_TEMP_14
	return

Hisui_Jubileu_EventScript_TaleCaiuDoCeu::
	lock
	faceplayer
	msgbox Hisui_Jubileu_EventScript_TaleCaiuDoCeu_Text, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 20
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Jubileu_EventScript_TaleCaiuDoCeu_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_CAIUDOCEU
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Jubileu_EventScript_TaleCaiuDoCeu_Text::
	.string "AKARI: Você caiu do CÉU! Bem ali, da\n"
	.string "fenda! E sabe falar com POKéMON!\p"
	.string "O capitão CYLLENE diz: quem não\n"
	.string "trabalha, não come. Então você é da\l"
	.string "EQUIPE DE PESQUISA agora. Como eu!\p"
	.string "Aqui quase todo mundo tem medo de\n"
	.string "POKéMON. O professor quer mudar isso.$"

Hisui_Jubileu_EventScript_TaleCaiuDoCeu_After::
	.string "AKARI: Uma voz falou com você lá em\n"
	.string "cima? BUSQUE TODOS OS POKéMON?\p"
	.string "Que sorte! Eu só ouço o meu estômago.$"

