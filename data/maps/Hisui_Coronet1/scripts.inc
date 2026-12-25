Hisui_Coronet1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Coronet1_OnTransition
	.byte 0

Hisui_Coronet1_OnTransition::
	call Hisui_Coronet1_ShowElectrode
	end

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

Hisui_Coronet1_EventScript_Item1::
	finditem ITEM_HARD_STONE
	end

Hisui_Coronet1_EventScript_Item2::
	finditem ITEM_LINKING_CORD
	end

Hisui_Coronet1_ShowElectrode::
	goto_if_set FLAG_HISUI_TALE_ELECTRODE, Hisui_Coronet1_HideElectrode
	goto_if_unset FLAG_HISUI_TALE_ARCANINE, Hisui_Coronet1_HideElectrode
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Hisui_Coronet1_HideElectrode
	clearflag FLAG_TEMP_14
	return

Hisui_Coronet1_HideElectrode::
	setflag FLAG_TEMP_14
	return

Hisui_Coronet1_EventScript_TaleElectrode::
	lock
	faceplayer
	msgbox Hisui_Coronet1_EventScript_TaleElectrode_Text, MSGBOX_DEFAULT
	giveitem ITEM_THUNDER_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Coronet1_EventScript_TaleElectrode_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_ELECTRODE
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Coronet1_EventScript_TaleElectrode_Text::
	.string "MELLI: Eu disse que o meu ELECTRODE\n"
	.string "estava ÓTIMO! Ele só está... explodindo.\l"
	.string "Um pouco. O tempo todo.\p"
	.string "Não me olhe assim! Vá lá e resolva, já\n"
	.string "que é tão especial!$"

Hisui_Coronet1_EventScript_TaleElectrode_After::
	.string "BUM. E depois, silêncio.\p"
	.string "MELLI: Eu tinha tudo sob controle. ...Não\n"
	.string "conte para o ADAMAN que eu agradeci.$"

