Route20_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route20_OnTransition
	.byte 0

Route20_OnTransition::
	call_if_unset FLAG_STOPPED_SEAFOAM_B3F_CURRENT, Route20_EventScript_ResetSeafoamBouldersForB3F
	call_if_unset FLAG_STOPPED_SEAFOAM_B4F_CURRENT, Route20_EventScript_ResetSeafoamBouldersForB4F
	end

Route20_EventScript_ResetSeafoamBouldersForB3F::
	clearflag FLAG_HIDE_SEAFOAM_1F_BOULDER_1
	clearflag FLAG_HIDE_SEAFOAM_1F_BOULDER_2
	setflag FLAG_HIDE_SEAFOAM_B1F_BOULDER_1
	setflag FLAG_HIDE_SEAFOAM_B1F_BOULDER_2
	setflag FLAG_HIDE_SEAFOAM_B2F_BOULDER_1
	setflag FLAG_HIDE_SEAFOAM_B2F_BOULDER_2
	setflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_1
	setflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_2
	return

Route20_EventScript_ResetSeafoamBouldersForB4F::
	clearflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_3
	clearflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_4
	clearflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_5
	clearflag FLAG_HIDE_SEAFOAM_B3F_BOULDER_6
	setflag FLAG_HIDE_SEAFOAM_B4F_BOULDER_1
	setflag FLAG_HIDE_SEAFOAM_B4F_BOULDER_2
	return

Route20_EventScript_SeafoamIslandsSign::
	msgbox Route20_Text_SeafoamIslands, MSGBOX_SIGN
	end

Route20_Text_BarryIntro::
	.string "A água é rasa aqui. Tem muita gente\n"
	.string "nadando.$"

Route20_Text_BarryDefeat::
	.string "Splash!$"

Route20_Text_BarryPostBattle::
	.string "Queria montar no meu POKéMON. Aposto\n"
	.string "que você nem se cansa.$"

Route20_Text_ShirleyIntro::
	.string "SEAFOAM é um refúgio tranquilo. Estou\n"
	.string "de férias aqui.$"

Route20_Text_ShirleyDefeat::
	.string "Pare com isso!$"

Route20_Text_ShirleyPostBattle::
	.string "Há uma caverna enorme embaixo desta\n"
	.string "ilha.$"

Route20_Text_TiffanyIntro::
	.string "Adoro boiar com os peixes no meio das\n"
	.string "ondas.$"

Route20_Text_TiffanyDefeat::
	.string "Aiê!$"

Route20_Text_TiffanyPostBattle::
	.string "Quer boiar comigo?$"

Route20_Text_IreneIntro::
	.string "Também está de férias?$"

Route20_Text_IreneDefeat::
	.string "Você não teve pena!$"

Route20_Text_IrenePostBattle::
	.string "Antigamente, SEAFOAM era uma ilha só.$"

Route20_Text_DeanIntro::
	.string "Olhe só o meu físico!$"

Route20_Text_DeanDefeat::
	.string "Que fracote!$"

Route20_Text_DeanPostBattle::
	.string "Eu devia ter fortalecido meus POKéMON,\n"
	.string "não a mim!$"

Route20_Text_DarrinIntro::
	.string "Por que anda em cima de um POKéMON? Não\n"
	.string "sabe nadar?$"

Route20_Text_DarrinDefeat::
	.string "Ai! Fui torpedeado!$"

Route20_Text_DarrinPostBattle::
	.string "Andar em cima de um POKéMON parece\n"
	.string "divertido!$"

Route20_Text_RogerIntro::
	.string "Vim até aqui no meu POKéMON pássaro.$"

Route20_Text_RogerDefeat::
	.string "Ah, não! E agora, o que eu faço?$"

Route20_Text_RogerPostBattle::
	.string "Meus pássaros estão exaustos. Não\n"
	.string "podem me levar de volta com FLY!$"

Route20_Text_NoraIntro::
	.string "Meu namorado me deu pérolas enormes.$"

Route20_Text_NoraDefeat::
	.string "Ah, não! Minhas pérolas estavam com\n"
	.string "eles!$"

Route20_Text_NoraPostBattle::
	.string "Será que minhas pérolas crescem dentro\n"
	.string "do CLOYSTER?$"

Route20_Text_MissyIntro::
	.string "Vim nadando de CINNABAR ISLAND. Não\n"
	.string "foi fácil, viu.$"

Route20_Text_MissyDefeat::
	.string "Que decepção!$"

Route20_Text_MissyPostBattle::
	.string "POKéMON tomaram conta de uma mansão\n"
	.string "abandonada em CINNABAR.\p"
	.string "Agora ela é chamada de MANSÃO POKéMON.$"

Route20_Text_MelissaIntro::
	.string "CINNABAR, a oeste, tem um LABORATÓRIO\n"
	.string "de POKéMON.\p"
	.string "Meu papai trabalha lá.$"

Route20_Text_MelissaDefeat::
	.string "Espere! Era para você esperar!$"

Route20_Text_MelissaPostBattle::
	.string "CINNABAR é uma ilha vulcânica.\p"
	.string "Dizem que ela surgiu do mar na erupção\n"
	.string "de um vulcão.$"

Route20_Text_SeafoamIslands::
	.string "SEAFOAM ISLANDS$"

Route20_Text_MistyTrainsHere::
	.string "TREINADORES fortes e POKéMON de ÁGUA\n"
	.string "são comuns por aqui.\p"
	.string "Dizem que a MISTY, do GINÁSIO de\n"
	.string "CERULEAN, treina neste lugar.$"
