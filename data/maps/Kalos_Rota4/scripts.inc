Kalos_Rota4_MapScripts::
	.byte 0

Kalos_Rota4_EventScript_Sign1::
	msgbox Kalos_Rota4_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota4_EventScript_Sign1_Text::
	.string "ROTA 4\p"
	.string "Jardins do caminho das flores. Norte:\n"
	.string "LUMIOSE$"

Kalos_Rota4_EventScript_Rival::
	lock
	faceplayer
	msgbox Kalos_Rota4_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_RIVAL_1, Kalos_Rota4_EventScript_Rival_Lose
	msgbox Kalos_Rota4_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_KANGASKHANITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota4_EventScript_Rival_Intro::
	.string "SERENA: Você é o vizinho novo do\n"
	.string "professor? Eu sou a SERENA!\p"
	.string "A minha mãe corre com RHYHORN. Eu quero\n"
	.string "achar o MEU sonho. Me ajuda a procurar?$"

Kalos_Rota4_EventScript_Rival_Lose::
	.string "SERENA: Um passo de cada vez!$"

Kalos_Rota4_EventScript_Rival_After::
	.string "SERENA: Acho que o meu sonho tem\n"
	.string "música. Fica com isto, por sorte!$"

Kalos_Rota4_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA4_T1, Kalos_Rota4_EventScript_T1_Intro, Kalos_Rota4_EventScript_T1_Lose
	msgbox Kalos_Rota4_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota4_EventScript_T1_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Kalos_Rota4_EventScript_T1_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Kalos_Rota4_EventScript_T1_After::
	.string "Tenho três repetidas, quer?$"

Kalos_Rota4_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA4_T2, Kalos_Rota4_EventScript_T2_Intro, Kalos_Rota4_EventScript_T2_Lose
	msgbox Kalos_Rota4_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota4_EventScript_T2_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Kalos_Rota4_EventScript_T2_Lose::
	.string "Coragem eu tive.$"

Kalos_Rota4_EventScript_T2_After::
	.string "Vou contar para ele que foi por pouco.$"

Kalos_Rota4_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA4_T3, Kalos_Rota4_EventScript_T3_Intro, Kalos_Rota4_EventScript_T3_Lose
	msgbox Kalos_Rota4_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota4_EventScript_T3_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Kalos_Rota4_EventScript_T3_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Kalos_Rota4_EventScript_T3_After::
	.string "Acho que estou crescendo.$"

Kalos_Rota4_EventScript_Item1::
	finditem ITEM_NET_BALL
	end

Kalos_Rota4_EventScript_Item2::
	finditem ITEM_SUN_STONE
	end

