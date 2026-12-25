Hisui_Coronet2_MapScripts::
	.byte 0

Hisui_Coronet2_EventScript_Sign1::
	msgbox Hisui_Coronet2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Coronet2_EventScript_Sign1_Text::
	.string "CAMINHO DOS PILARES\p"
	.string "O céu rachou logo acima.$"

Hisui_Coronet2_EventScript_Rival::
	lock
	faceplayer
	msgbox Hisui_Coronet2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_RIVAL_3, Hisui_Coronet2_EventScript_Rival_Lose
	msgbox Hisui_Coronet2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Coronet2_EventScript_Rival_Intro::
	.string "AKARI: Depois dali só tem céu. Você vai\n"
	.string "voltar para o seu tempo, né?\p"
	.string "Então luta comigo uma última vez.\n"
	.string "Devagar, para durar!$"

Hisui_Coronet2_EventScript_Rival_Lose::
	.string "AKARI: Acabou tão rápido...$"

Hisui_Coronet2_EventScript_Rival_After::
	.string "AKARI: Daqui a centenas de anos alguém\n"
	.string "vai ler a minha POKéDEX. Se for você,\l"
	.string "sorri. Eu vou saber.$"

Hisui_Coronet2_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CORONET2_T1, Hisui_Coronet2_EventScript_T1_Intro, Hisui_Coronet2_EventScript_T1_Lose
	msgbox Hisui_Coronet2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T1_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Hisui_Coronet2_EventScript_T1_Lose::
	.string "O dia ainda não acabou... acabou?$"

Hisui_Coronet2_EventScript_T1_After::
	.string "Prometo de novo amanhã.$"

Hisui_Coronet2_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CORONET2_T2, Hisui_Coronet2_EventScript_T2_Intro, Hisui_Coronet2_EventScript_T2_Lose
	msgbox Hisui_Coronet2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T2_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Hisui_Coronet2_EventScript_T2_Lose::
	.string "Um dia. Hoje não.$"

Hisui_Coronet2_EventScript_T2_After::
	.string "Deixa um lugar para mim lá.$"

Hisui_Coronet2_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CORONET2_T3, Hisui_Coronet2_EventScript_T3_Intro, Hisui_Coronet2_EventScript_T3_Lose
	msgbox Hisui_Coronet2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet2_EventScript_T3_Intro::
	.string "Todo mundo aqui me conhece. Agora você\n"
	.string "também!$"

Hisui_Coronet2_EventScript_T3_Lose::
	.string "E agora eu conheço você.$"

Hisui_Coronet2_EventScript_T3_After::
	.string "Fala para eles que eu lutei bem!$"

Hisui_Coronet2_EventScript_LegendPalkia::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Hisui_Coronet2_EventScript_LegendPalkia_Asleep
	setwildbattle SPECIES_PALKIA, 61
	waitse
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	setflag FLAG_HISUI_HIDE_PALKIA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Hisui_Coronet2_EventScript_LegendPalkia_Asleep::
	msgbox Hisui_Coronet2_EventScript_LegendPalkia_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet2_EventScript_LegendPalkia_Text::
	.string "O horizonte dobra feito papel. No meio\n"
	.string "da dobra, uma pérola gigante respira.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Hisui_Coronet2_EventScript_Item1::
	finditem ITEM_PP_MAX
	end

Hisui_Coronet2_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

Hisui_Coronet2_EventScript_Item3::
	finditem ITEM_STAR_PIECE
	end

