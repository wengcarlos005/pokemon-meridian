Sinnoh_Pastoria_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Pastoria_OnTransition
	.byte 0

Sinnoh_Pastoria_OnTransition::
	call Sinnoh_Pastoria_ShowBomba
	end

Sinnoh_Pastoria_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign1::
	msgbox Sinnoh_Pastoria_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign1_Text::
	.string "PASTORIA\p"
	.string "Cidade do grande pântano.$"

Sinnoh_Pastoria_EventScript_Sign2::
	msgbox Sinnoh_Pastoria_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Pastoria_EventScript_Sign2_Text::
	.string "GINÁSIO DE PASTORIA\p"
	.string "LÍDER: CRASHER WAKE\p"
	.string "O mascarado das águas!$"

Sinnoh_Pastoria_EventScript_GateE::
	msgbox Sinnoh_Pastoria_EventScript_GateE_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_GateE_Text::
	.string "O céu de SUNYSHORE ficou preto, e a\n"
	.string "cidade está sem luz. Ninguém passa\l"
	.string "enquanto o MONTE CORONET brilhar\l"
	.string "daquele jeito!$"

Sinnoh_Pastoria_EventScript_Npc1::
	msgbox Sinnoh_Pastoria_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_Npc1_Text::
	.string "WAAAAKE! WAAAAKE! Desculpa. É o meu\n"
	.string "jeito de dizer oi.$"

Sinnoh_Pastoria_EventScript_Npc2::
	msgbox Sinnoh_Pastoria_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Pastoria_EventScript_Npc2_Text::
	.string "Perdi uma bota no pântano. E a outra\n"
	.string "também.$"

Sinnoh_Pastoria_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	msgbox Sinnoh_Pastoria_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Pastoria_EventScript_Pet1_Text::
	.string "Croa... gunk. (Olhar de lado.)$"

Sinnoh_Pastoria_ShowBomba::
	goto_if_set FLAG_SINNOH_TALE_BOMBA, Sinnoh_Pastoria_HideBomba
	goto_if_unset FLAG_SINNOH_TALE_LOOKER, Sinnoh_Pastoria_HideBomba
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Sinnoh_Pastoria_HideBomba
	clearflag FLAG_TEMP_14
	return

Sinnoh_Pastoria_HideBomba::
	setflag FLAG_TEMP_14
	return

Sinnoh_Pastoria_EventScript_TaleBomba::
	lock
	faceplayer
	msgbox Sinnoh_Pastoria_EventScript_TaleBomba_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_BOMBA, Sinnoh_Pastoria_EventScript_TaleBomba_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_BOMBA, Sinnoh_Pastoria_EventScript_TaleBomba_F1_Lose
Sinnoh_Pastoria_EventScript_TaleBomba_F1::
	msgbox Sinnoh_Pastoria_EventScript_TaleBomba_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_BOMBA
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Pastoria_EventScript_TaleBomba_Text::
	.string "GALÁCTICO: Uf... uf... Este pacote pesa!\n"
	.string "E faz tique-taque...\p"
	.string "O quê? Você de novo?! Sai! Eu tenho que\n"
	.string "levar isto ao LAGO VALOR!$"

Sinnoh_Pastoria_EventScript_TaleBomba_F1_Lose::
	.string "GALÁCTICO: Não derruba! Não derruba!$"

Sinnoh_Pastoria_EventScript_TaleBomba_After::
	.string "GALÁCTICO: O CYRUS vai refazer o mundo,\n"
	.string "e você não vai estar nele!\p"
	.string "(Ele correu para o leste. No chão ficou\n"
	.string "um bilhete: OS TRÊS LAGOS.)$"

