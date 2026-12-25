Hisui_Celestica_Base_MapScripts::
	.byte 0

Hisui_Celestica_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_HISUI_GRUNT_1, Hisui_Celestica_Base_EventScript_Grunt1_Intro, Hisui_Celestica_Base_EventScript_Grunt1_Lose
	msgbox Hisui_Celestica_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Celestica_Base_EventScript_Grunt1_Intro::
	.string "Parada! As irmãs do pântano cobram\n"
	.string "pedágio até em ruína!$"

Hisui_Celestica_Base_EventScript_Grunt1_Lose::
	.string "As irmãs vão rir de mim.$"

Hisui_Celestica_Base_EventScript_Grunt1_After::
	.string "O velho nos pagou para vigiar. Pagou em\n"
	.string "batata.$"

Hisui_Celestica_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_HISUI_GRUNT_2, Hisui_Celestica_Base_EventScript_Grunt2_Intro, Hisui_Celestica_Base_EventScript_Grunt2_Lose
	msgbox Hisui_Celestica_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Celestica_Base_EventScript_Grunt2_Intro::
	.string "Capitã ZISU, da SEGURANÇA! Eu não\n"
	.string "queria isto. Mas ordem é ordem!$"

Hisui_Celestica_Base_EventScript_Grunt2_Lose::
	.string "Que bom que perdi.$"

Hisui_Celestica_Base_EventScript_Grunt2_After::
	.string "Ele não dorme há dias. Fala com ele, por\n"
	.string "favor.$"

Hisui_Celestica_Base_EventScript_Boss::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Hisui_Celestica_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_BOSS, Hisui_Celestica_Base_EventScript_Boss_Lose
	msgbox Hisui_Celestica_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_HISUI_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_HERACRONITE
	release
	end

Hisui_Celestica_Base_EventScript_Boss_Intro::
	.string "KAMADO: Eu já vi POKéMON queimarem uma\n"
	.string "cidade. A MINHA cidade.\p"
	.string "O céu rachou e você caiu dele. Se eu\n"
	.string "fechar os caminhos, talvez reste alguém\l"
	.string "vivo. Volte!$"

Hisui_Celestica_Base_EventScript_Boss_Lose::
	.string "KAMADO: Então... não era você. Nunca foi.$"

Hisui_Celestica_Base_EventScript_Boss_After::
	.string "KAMADO: O medo fala com a minha voz há\n"
	.string "anos.\p"
	.string "As trilhas estão abertas. Vá, antes que\n"
	.string "eu mude de ideia.$"

