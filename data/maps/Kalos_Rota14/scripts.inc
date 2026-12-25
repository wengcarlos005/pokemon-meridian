Kalos_Rota14_MapScripts::
	.byte 0

Kalos_Rota14_EventScript_Sign1::
	msgbox Kalos_Rota14_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota14_EventScript_Sign1_Text::
	.string "TRILHA DO BREJO\p"
	.string "Não siga as luzinhas.$"

Kalos_Rota14_EventScript_Rival::
	lock
	faceplayer
	msgbox Kalos_Rota14_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_RIVAL_2, Kalos_Rota14_EventScript_Rival_Lose
	msgbox Kalos_Rota14_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_HERACRONITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota14_EventScript_Rival_Intro::
	.string "SERENA: A EQUIPE FLARE prometeu à\n"
	.string "minha amiga um mundo bonito. Bonito e\l"
	.string "vazio.\p"
	.string "Eu fiquei com tanta raiva! Me deixa\n"
	.string "lutar!$"

Kalos_Rota14_EventScript_Rival_Lose::
	.string "SERENA: Respira, SERENA. Respira.$"

Kalos_Rota14_EventScript_Rival_After::
	.string "SERENA: Um mundo bonito tem gente\n"
	.string "dentro. Mostra isso para eles em\l"
	.string "LUMIOSE!$"

Kalos_Rota14_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA14_T1, Kalos_Rota14_EventScript_T1_Intro, Kalos_Rota14_EventScript_T1_Lose
	msgbox Kalos_Rota14_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota14_EventScript_T1_Intro::
	.string "Quero um retrato da minha vitória!$"

Kalos_Rota14_EventScript_T1_Lose::
	.string "Pode apagar essa foto.$"

Kalos_Rota14_EventScript_T1_After::
	.string "Fica a foto da amizade, então.$"

Kalos_Rota14_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA14_T2, Kalos_Rota14_EventScript_T2_Intro, Kalos_Rota14_EventScript_T2_Lose
	msgbox Kalos_Rota14_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota14_EventScript_T2_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Kalos_Rota14_EventScript_T2_Lose::
	.string "Continuo a três vitórias...$"

Kalos_Rota14_EventScript_T2_After::
	.string "O meu recorde é três. Não ria.$"

Kalos_Rota14_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA14_T3, Kalos_Rota14_EventScript_T3_Intro, Kalos_Rota14_EventScript_T3_Lose
	msgbox Kalos_Rota14_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota14_EventScript_T3_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Kalos_Rota14_EventScript_T3_Lose::
	.string "Hoje nada dá certo.$"

Kalos_Rota14_EventScript_T3_After::
	.string "Pelo menos a paisagem é linda.$"

Kalos_Rota14_EventScript_Item1::
	finditem ITEM_BLACK_SLUDGE
	end

Kalos_Rota14_EventScript_Item2::
	finditem ITEM_DUSK_STONE
	end

