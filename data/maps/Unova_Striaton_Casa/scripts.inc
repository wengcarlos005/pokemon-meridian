Unova_Striaton_Casa_MapScripts::
	.byte 0

Unova_Striaton_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_STRIATON_CASA, Unova_Striaton_Casa_EventScript_Resident_Done
	msgbox Unova_Striaton_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_STRIATON_CASA
Unova_Striaton_Casa_EventScript_Resident_Done::
	msgbox Unova_Striaton_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Striaton_Casa_EventScript_Resident_Text::
	.string "Eu estudo os sonhos dos POKéMON! Esta\n"
	.string "bola veio de um deles.$"

Unova_Striaton_Casa_EventScript_Resident_After::
	.string "Se acordar com pelúcia na mão, foi um\n"
	.string "MUNNA.$"

