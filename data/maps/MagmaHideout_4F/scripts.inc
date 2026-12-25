MagmaHideout_4F_MapScripts::
	.byte 0

MagmaHideout_4F_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MagmaHideout_4F_Text_MaxieAwakenGroudon, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_RESULT, 1
	playse SE_M_DETECT
	dofieldeffectsparkle 18, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 1
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 150
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON_SLEEPING
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitstate
	delay 60
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonExit
	waitmovement 0
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	delay 4
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, MagmaHideout_4F_Movement_MaxieLookAround
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieGroudonWhatsWrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieOhItWasYou, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAXIE_MAGMA_HIDEOUT, MagmaHideout_4F_Text_MaxieDefeat
	msgbox MagmaHideout_4F_Text_MaxieImGoingAfterGroudon, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MagmaHideout_4F_Movement_GroudonApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

MagmaHideout_4F_Movement_GroudonExit:
	slide_up
	slide_up
	step_end

MagmaHideout_4F_Movement_MaxieLookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	delay_16
	step_end

MagmaHideout_4F_EventScript_Grunt11::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_11, MagmaHideout_4F_Text_Grunt11Intro, MagmaHideout_4F_Text_Grunt11Defeat
	msgbox MagmaHideout_4F_Text_Grunt11PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt12::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_12, MagmaHideout_4F_Text_Grunt12Intro, MagmaHideout_4F_Text_Grunt12Defeat
	msgbox MagmaHideout_4F_Text_Grunt12PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt13::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_13, MagmaHideout_4F_Text_Grunt13Intro, MagmaHideout_4F_Text_Grunt13Defeat
	msgbox MagmaHideout_4F_Text_Grunt13PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MAGMA_HIDEOUT, MagmaHideout_4F_Text_TabithaIntro, MagmaHideout_4F_Text_TabithaDefeat
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_Text_Grunt11Intro:
	.string "Também quero ver GROUDON, mas não me\n"
	.string "deixam ver nem o rabo dele…\p"
	.string "Que frustração.\p"
	.string "Ah, não! Dei com a língua nos dentes\n"
	.string "sobre GROUDON!$"

MagmaHideout_4F_Text_Grunt11Defeat:
	.string "Acho que é impossível vencer sem a\n"
	.string "mente calma…$"

MagmaHideout_4F_Text_Grunt11PostBattle:
	.string "Será que GROUDON tem mesmo rabo?$"

MagmaHideout_4F_Text_Grunt12Intro:
	.string "Fuhahaha! Logo! Muito em breve! Nosso\n"
	.string "grande objetivo será alcançado!$"

MagmaHideout_4F_Text_Grunt12Defeat:
	.string "Grrr… Cheguei tão longe, e agora isto?$"

MagmaHideout_4F_Text_Grunt12PostBattle:
	.string "SENHOR MAXIE! Um invasor está indo até\n"
	.string "aí!$"

MagmaHideout_4F_Text_Grunt13Intro:
	.string "Ainda não acabou! Você não vai passar\n"
	.string "tão fácil!$"

MagmaHideout_4F_Text_Grunt13Defeat:
	.string "Foi tão fácil me derrubar?$"

MagmaHideout_4F_Text_Grunt13PostBattle:
	.string "V-vamos, só mais uma…$"

MagmaHideout_4F_Text_TabithaIntro:
	.string "Hehehe! Já que chegou até aqui, vou\n"
	.string "contar!\p"
	.string "Isso mesmo! Ali na frente, GROUDON\n"
	.string "dorme!\p"
	.string "MAXIE foi até ele há poucos segundos!\p"
	.string "Logo ele vai despertar! Hehe! Hehehe!$"

MagmaHideout_4F_Text_TabithaDefeat:
	.string "Derrubado de novo… Hehe…$"

MagmaHideout_4F_Text_TabithaPostBattle:
	.string "…E, enquanto você perdia tempo comigo,\n"
	.string "MAXIE já deve ter despertado GROUDON…$"

MagmaHideout_4F_Text_MaxieAwakenGroudon:
	.string "MAXIE: GROUDON…\p"
	.string "Nada conseguia despertar você do seu\n"
	.string "sono no magma…\p"
	.string "Era este BLUE ORB que você buscava,\n"
	.string "não era?\p"
	.string "Eu lhe trouxe o BLUE ORB. Que o brilho\n"
	.string "dele o desperte!\p"
	.string "E me mostre… Mostre toda a extensão do\n"
	.string "seu poder!$"

MagmaHideout_4F_Text_MaxieGroudonWhatsWrong:
	.string "MAXIE: GROUDON! O que houve?\p"
	.string "O BLUE ORB não era a chave?\p"
	.string "GROUDON! Aonde você foi…$"

MagmaHideout_4F_Text_MaxieOhItWasYou:
	.string "MAXIE: Ah, então foi você?\p"
	.string "Vi você se metendo aqui e ali sem\n"
	.string "convite…\p"
	.string "Agora entendi! Você deve ter feito\n"
	.string "algum truque barato!$"

MagmaHideout_4F_Text_MaxieDefeat:
	.string "Como você lida tão bem com os POKéMON?$"

MagmaHideout_4F_Text_MaxieImGoingAfterGroudon:
	.string "MAXIE: Deve haver um motivo para\n"
	.string "GROUDON ter fugido…\p"
	.string "É isso que quer dizer, não é?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Humpf… Acha que eu não sabia?\p"
	.string "Sem GROUDON, este maldito vulcão não me\n"
	.string "serve mais.\p"
	.string "Vou atrás de GROUDON, então aqui nos\n"
	.string "separamos!$"
