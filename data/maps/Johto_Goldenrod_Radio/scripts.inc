Johto_Goldenrod_Radio_MapScripts::
	.byte 0

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_RADIO_1, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Intro, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Intro::
	.string "Fique fora! Estamos no ar!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Lose::
	.string "Você é para valer!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_After::
	.string "A estrada à frente é sua.$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_RADIO_2, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Intro, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Intro::
	.string "A música chama os que dormem!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Lose::
	.string "Você é para valer!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_After::
	.string "A estrada à frente é sua.$"

Johto_Goldenrod_Radio_EventScript_Archer::
	lock
	faceplayer
	msgbox Johto_Goldenrod_Radio_EventScript_Archer_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_ARCHER, Johto_Goldenrod_Radio_EventScript_Archer_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Archer_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SAGA_JOHTO_RADIO_FREED
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_MASTER_BALL
	release
	end

Johto_Goldenrod_Radio_EventScript_Archer_Intro::
	.string "GIOVANNI nos deixou. Então criamos uma\n"
	.string "voz que ele não pode ignorar.\p"
	.string "Há três anos, KANTO tremeu. Nós\n"
	.string "gravamos. Agora JOHTO canta junto!$"

Johto_Goldenrod_Radio_EventScript_Archer_Lose::
	.string "O transmissor… está chamando todos\n"
	.string "eles, não só o chefe…$"

Johto_Goldenrod_Radio_EventScript_Archer_After::
	.string "ARCHER: Você também sentiu, não foi?\n"
	.string "Eles ouviram. Agora estão acordados.$"

