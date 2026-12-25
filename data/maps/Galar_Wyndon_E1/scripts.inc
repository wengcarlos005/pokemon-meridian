Galar_Wyndon_E1_MapScripts::
	.byte 0

Galar_Wyndon_E1_EventScript_Master_Wait::
	msgbox Galar_Wyndon_E1_EventScript_Master_WaitText, MSGBOX_DEFAULT
	release
	end

Galar_Wyndon_E1_EventScript_Master_WaitText::
	.string "O estádio está vazio e o céu ficou roxo!\n"
	.string "Algo despertou debaixo do castelo de\l"
	.string "HAMMERLOCKE. O HOP correu para lá!$"

Galar_Wyndon_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	goto_if_unset FLAG_GALAR_TALE_NOITENEGRA, Galar_Wyndon_E1_EventScript_Master_Wait
	msgbox Galar_Wyndon_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEAGUE_MARNIE
	trainerbattle_no_intro TRAINER_GALAR_LEAGUE_MARNIE, Galar_Wyndon_E1_EventScript_Master_Lose
	setflag FLAG_GALAR_BEAT_E1
	msgbox Galar_Wyndon_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_GALAR_WYNDON_E2, 5, 18
	waitstate
	release
	end

Galar_Wyndon_E1_EventScript_Master_Intro::
	.string "MARNIE: O meu irmão canta, eu venço. É\n"
	.string "assim lá em casa.\p"
	.string "Todo mundo de SPIKEMUTH está me vendo.\n"
	.string "Não posso sorrir. Mas quero.$"

Galar_Wyndon_E1_EventScript_Master_Lose::
	.string "MARNIE: Valeu. De verdade.$"

Galar_Wyndon_E1_EventScript_Master_After::
	.string "MARNIE: Tá, eu sorri. Não conta para\n"
	.string "ninguém.$"

