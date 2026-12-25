Sinnoh_Canalave_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Canalave_OnTransition
	.byte 0

Sinnoh_Canalave_OnTransition::
	call Sinnoh_Canalave_ShowExplosao
	end

Sinnoh_Canalave_EventScript_Sign1::
	msgbox Sinnoh_Canalave_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Canalave_EventScript_Sign1_Text::
	.string "CANALAVE\p"
	.string "A cidade portuária do canal.$"

Sinnoh_Canalave_EventScript_Sign2::
	msgbox Sinnoh_Canalave_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Canalave_EventScript_Sign2_Text::
	.string "GINÁSIO DE CANALAVE\p"
	.string "LÍDER: BYRON\p"
	.string "O homem de corpo de aço!$"

Sinnoh_Canalave_EventScript_Npc1::
	msgbox Sinnoh_Canalave_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_EventScript_Npc1_Text::
	.string "O BYRON é pai do ROARK. No Natal eles\n"
	.string "trocam picaretas.$"

Sinnoh_Canalave_EventScript_Npc2::
	msgbox Sinnoh_Canalave_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Canalave_EventScript_Npc2_Text::
	.string "De noite, dizem, uma estalagem fechada\n"
	.string "chama pelo seu nome.$"

Sinnoh_Canalave_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PRINPLUP, CRY_MODE_NORMAL
	msgbox Sinnoh_Canalave_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Canalave_EventScript_Pet1_Text::
	.string "Prin! (Muito orgulhoso.)$"

Sinnoh_Canalave_ShowExplosao::
	goto_if_set FLAG_SINNOH_TALE_EXPLOSAO, Sinnoh_Canalave_HideExplosao
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Sinnoh_Canalave_HideExplosao
	clearflag FLAG_TEMP_14
	return

Sinnoh_Canalave_HideExplosao::
	setflag FLAG_TEMP_14
	return

Sinnoh_Canalave_EventScript_TaleExplosao::
	lock
	faceplayer
	msgbox Sinnoh_Canalave_EventScript_TaleExplosao_Text, MSGBOX_DEFAULT
	giveitem ITEM_MAX_POTION, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Sinnoh_Canalave_EventScript_TaleExplosao_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_EXPLOSAO
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Canalave_EventScript_TaleExplosao_Text::
	.string "ROWAN: Você sentiu? O chão tremeu! A\n"
	.string "televisão diz: explodiu o LAGO VALOR!\p"
	.string "Três POKéMON dormem nos três lagos:\n"
	.string "MESPRIT, AZELF e UXIE. A EQUIPE\l"
	.string "GALÁCTICA quer os três!\p"
	.string "Vá ao VALOR, na ROTA 214. Depois ao\n"
	.string "VERDADE, na ROTA 202. O BARRY correu\l"
	.string "para o LAGO ACUIDADE, no norte!$"

Sinnoh_Canalave_EventScript_TaleExplosao_After::
	.string "ROWAN: Corra! Sessenta anos e eu nunca\n"
	.string "tive tanto medo.$"

