Sinnoh_Rota208_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Rota208_OnTransition
	.byte 0

Sinnoh_Rota208_OnTransition::
	call Sinnoh_Rota208_ShowCoronet
	call Sinnoh_Rota208_ShowColunaLanca
	call Sinnoh_Rota208_ShowDistorcao
	end

Sinnoh_Rota208_EventScript_Sign1::
	msgbox Sinnoh_Rota208_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota208_EventScript_Sign1_Text::
	.string "ROTA 208\p"
	.string "Passagem do MONTE CORONET. Leste:\n"
	.string "HEARTHOME$"

Sinnoh_Rota208_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T1, Sinnoh_Rota208_EventScript_T1_Intro, Sinnoh_Rota208_EventScript_T1_Lose
	msgbox Sinnoh_Rota208_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T1_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Sinnoh_Rota208_EventScript_T1_Lose::
	.string "Desmanchou tudo!$"

Sinnoh_Rota208_EventScript_T1_After::
	.string "Duas horas de escova, no mínimo.$"

Sinnoh_Rota208_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T2, Sinnoh_Rota208_EventScript_T2_Intro, Sinnoh_Rota208_EventScript_T2_Lose
	msgbox Sinnoh_Rota208_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Sinnoh_Rota208_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Sinnoh_Rota208_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Sinnoh_Rota208_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T3, Sinnoh_Rota208_EventScript_T3_Intro, Sinnoh_Rota208_EventScript_T3_Lose
	msgbox Sinnoh_Rota208_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T3_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Sinnoh_Rota208_EventScript_T3_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Sinnoh_Rota208_EventScript_T3_After::
	.string "Fica mais um pouquinho?$"

Sinnoh_Rota208_EventScript_Item1::
	finditem ITEM_IRON_PLATE
	end

Sinnoh_Rota208_EventScript_Item2::
	finditem ITEM_MAX_ETHER
	end

Sinnoh_Rota208_ShowCoronet::
	goto_if_set FLAG_SINNOH_TALE_CORONET, Sinnoh_Rota208_HideCoronet
	goto_if_unset FLAG_SINNOH_TALE_PREDIOETERNA, Sinnoh_Rota208_HideCoronet
	clearflag FLAG_TEMP_14
	return

Sinnoh_Rota208_HideCoronet::
	setflag FLAG_TEMP_14
	return

Sinnoh_Rota208_EventScript_TaleCoronet::
	lock
	faceplayer
	msgbox Sinnoh_Rota208_EventScript_TaleCoronet_Text, MSGBOX_DEFAULT
	msgbox Sinnoh_Rota208_EventScript_TaleCoronet_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_CORONET
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota208_EventScript_TaleCoronet_Text::
	.string "CYRUS: Dizem que SINNOH nasceu aqui, no\n"
	.string "MONTE CORONET.\p"
	.string "Um mundo sem brigas teria sido\n"
	.string "possível. Mas o coração é incompleto, e\l"
	.string "estraga tudo.\p"
	.string "Eu procuro o poder para refazer o\n"
	.string "começo.$"

Sinnoh_Rota208_EventScript_TaleCoronet_After::
	.string "CYRUS: Se você busca o mesmo, ajude. Se\n"
	.string "não, não atrapalhe.$"

Sinnoh_Rota208_ShowColunaLanca::
	goto_if_unset FLAG_SINNOH_VILLAIN_GONE, Sinnoh_Rota208_HideColunaLanca
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Sinnoh_Rota208_HideColunaLanca
	clearflag FLAG_TEMP_15
	return

Sinnoh_Rota208_HideColunaLanca::
	setflag FLAG_TEMP_15
	return

Sinnoh_Rota208_EventScript_TaleColunaLanca::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_TALE_COLUNALANCA, Sinnoh_Rota208_EventScript_TaleColunaLanca_Done
	msgbox Sinnoh_Rota208_EventScript_TaleColunaLanca_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Sinnoh_Rota208_EventScript_TaleColunaLanca_Go
Sinnoh_Rota208_EventScript_TaleColunaLanca_Done::
	msgbox Sinnoh_Rota208_EventScript_TaleColunaLanca_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Sinnoh_Rota208_EventScript_TaleColunaLanca_Go::
	closemessage
	setdynamicwarp MAP_SINNOH_ROTA208, 46, 11
	warp MAP_SINNOH_ROTA208_COLUNA_LANCA, 11, 17
	waitstate
	release
	end

Sinnoh_Rota208_EventScript_TaleColunaLanca_Text::
	.string "LOOKER: O CYRUS usou os três POKéMON\n"
	.string "dos lagos para criar a CORRENTE\l"
	.string "VERMELHA!\p"
	.string "Ele subiu a montanha até a COLUNA DA\n"
	.string "LANÇA. O céu lá em cima está abrindo.\p"
	.string "Eu conheço uma trilha. É perigoso.\n"
	.string "Vamos?$"

Sinnoh_Rota208_EventScript_TaleColunaLanca_Again::
	.string "LOOKER: Quer voltar à COLUNA DA LANÇA?$"

Sinnoh_Rota208_ShowDistorcao::
	goto_if_unset FLAG_SINNOH_TALE_COLUNALANCA, Sinnoh_Rota208_HideDistorcao
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Sinnoh_Rota208_HideDistorcao
	clearflag FLAG_TEMP_16
	return

Sinnoh_Rota208_HideDistorcao::
	setflag FLAG_TEMP_16
	return

Sinnoh_Rota208_EventScript_TaleDistorcao::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_TALE_DISTORCAO, Sinnoh_Rota208_EventScript_TaleDistorcao_Done
	msgbox Sinnoh_Rota208_EventScript_TaleDistorcao_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Sinnoh_Rota208_EventScript_TaleDistorcao_Go
Sinnoh_Rota208_EventScript_TaleDistorcao_Done::
	msgbox Sinnoh_Rota208_EventScript_TaleDistorcao_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Sinnoh_Rota208_EventScript_TaleDistorcao_Go::
	closemessage
	setdynamicwarp MAP_SINNOH_ROTA208, 37, 13
	warp MAP_SINNOH_ROTA208_DISTORCAO, 6, 17
	waitstate
	release
	end

Sinnoh_Rota208_EventScript_TaleDistorcao_Text::
	.string "CYNTHIA: O POKéMON que levou o CYRUS se\n"
	.string "chama GIRATINA. Ele foi banido para o\l"
	.string "outro lado do mundo.\p"
	.string "Lá não existe tempo nem espaço. Se\n"
	.string "aquele mundo rasgar, o nosso rasga\l"
	.string "junto.\p"
	.string "Eu vou entrar. Você vem comigo ao MUNDO\n"
	.string "DISTORÇÃO?$"

Sinnoh_Rota208_EventScript_TaleDistorcao_Again::
	.string "CYNTHIA: A passagem para o MUNDO\n"
	.string "DISTORÇÃO ainda está aberta. Vamos?$"

