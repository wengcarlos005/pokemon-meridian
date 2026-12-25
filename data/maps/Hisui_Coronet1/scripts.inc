Hisui_Coronet1_MapScripts::
	.byte 0

Hisui_Coronet1_EventScript_Sign1::
	msgbox Hisui_Coronet1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Coronet1_EventScript_Sign1_Text::
	.string "TERRAS ALTAS CORONET\p"
	.string "Magnetismo estranho. Norte: CELÉSTICA$"

Hisui_Coronet1_EventScript_Rival::
	lock
	faceplayer
	msgbox Hisui_Coronet1_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_RIVAL_2, Hisui_Coronet1_EventScript_Rival_Lose
	msgbox Hisui_Coronet1_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_SLOWBRONITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Coronet1_EventScript_Rival_Intro::
	.string "AKARI: O comandante mandou você\n"
	.string "embora... e eu fiquei calada. Me\l"
	.string "desculpa!\p"
	.string "Eu vim atrás. Me deixa provar que sou\n"
	.string "forte o bastante para ficar do seu\l"
	.string "lado!$"

Hisui_Coronet1_EventScript_Rival_Lose::
	.string "AKARI: Ainda assim eu fico!$"

Hisui_Coronet1_EventScript_Rival_After::
	.string "AKARI: Se te expulsarem de novo,\n"
	.string "expulsam nós dois. Pega!$"

Hisui_Coronet1_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CORONET1_T1, Hisui_Coronet1_EventScript_T1_Intro, Hisui_Coronet1_EventScript_T1_Lose
	msgbox Hisui_Coronet1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet1_EventScript_T1_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Hisui_Coronet1_EventScript_T1_Lose::
	.string "Todinho seu.$"

Hisui_Coronet1_EventScript_T1_After::
	.string "Guarde bem. Eu dou pouco.$"

Hisui_Coronet1_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CORONET1_T2, Hisui_Coronet1_EventScript_T2_Intro, Hisui_Coronet1_EventScript_T2_Lose
	msgbox Hisui_Coronet1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet1_EventScript_T2_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Hisui_Coronet1_EventScript_T2_Lose::
	.string "Agora estão com saudade da cama.$"

Hisui_Coronet1_EventScript_T2_After::
	.string "Eles gostaram de você. Eu também.$"

Hisui_Coronet1_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CORONET1_T3, Hisui_Coronet1_EventScript_T3_Intro, Hisui_Coronet1_EventScript_T3_Lose
	msgbox Hisui_Coronet1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Coronet1_EventScript_T3_Intro::
	.string "O silêncio daqui é bom para pensar... e\n"
	.string "lutar!$"

Hisui_Coronet1_EventScript_T3_Lose::
	.string "Pensei pouco, lutei menos.$"

Hisui_Coronet1_EventScript_T3_After::
	.string "Escute. Nem uma folha.$"

Hisui_Coronet1_EventScript_LegendDialga::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Hisui_Coronet1_EventScript_LegendDialga_Asleep
	setwildbattle SPECIES_DIALGA, 61
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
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
	setflag FLAG_HISUI_HIDE_DIALGA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Hisui_Coronet1_EventScript_LegendDialga_Asleep::
	msgbox Hisui_Coronet1_EventScript_LegendDialga_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet1_EventScript_LegendDialga_Text::
	.string "O seu relógio anda para trás. Um passo\n"
	.string "pesado, metálico, e ele para.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Hisui_Coronet1_EventScript_Item1::
	finditem ITEM_HARD_STONE
	end

Hisui_Coronet1_EventScript_Item2::
	finditem ITEM_LINKING_CORD
	end

