Sinnoh_Rota212_MapScripts::
	.byte 0

Sinnoh_Rota212_EventScript_Sign1::
	msgbox Sinnoh_Rota212_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota212_EventScript_Sign1_Text::
	.string "ROTA 212\p"
	.string "Brejo e jardins. Norte: HEARTHOME$"

Sinnoh_Rota212_EventScript_Rival::
	lock
	faceplayer
	msgbox Sinnoh_Rota212_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SINNOH_RIVAL_2, Sinnoh_Rota212_EventScript_Rival_Lose
	msgbox Sinnoh_Rota212_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_GALLADITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota212_EventScript_Rival_Intro::
	.string "BARRY: Te achei! A EQUIPE GALÁCTICA\n"
	.string "levou o POKéMON de um amigo meu.\p"
	.string "Eu preciso ficar forte. AGORA!$"

Sinnoh_Rota212_EventScript_Rival_Lose::
	.string "BARRY: Ainda não chega...$"

Sinnoh_Rota212_EventScript_Rival_After::
	.string "BARRY: Você freou aqueles caras.\n"
	.string "Obrigado. Não conta que eu disse isso!$"

Sinnoh_Rota212_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA212_T1, Sinnoh_Rota212_EventScript_T1_Intro, Sinnoh_Rota212_EventScript_T1_Lose
	msgbox Sinnoh_Rota212_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota212_EventScript_T1_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Sinnoh_Rota212_EventScript_T1_Lose::
	.string "Achei quem eu procurava!$"

Sinnoh_Rota212_EventScript_T1_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Sinnoh_Rota212_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA212_T2, Sinnoh_Rota212_EventScript_T2_Intro, Sinnoh_Rota212_EventScript_T2_Lose
	msgbox Sinnoh_Rota212_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota212_EventScript_T2_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Sinnoh_Rota212_EventScript_T2_Lose::
	.string "O caminho é todo seu.$"

Sinnoh_Rota212_EventScript_T2_After::
	.string "Boa viagem. De verdade.$"

Sinnoh_Rota212_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA212_T3, Sinnoh_Rota212_EventScript_T3_Intro, Sinnoh_Rota212_EventScript_T3_Lose
	msgbox Sinnoh_Rota212_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota212_EventScript_T3_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Sinnoh_Rota212_EventScript_T3_Lose::
	.string "Então conta mesmo assim?$"

Sinnoh_Rota212_EventScript_T3_After::
	.string "Amizade? Só isso? Uau.$"

Sinnoh_Rota212_EventScript_Item1::
	finditem ITEM_BIG_ROOT
	end

Sinnoh_Rota212_EventScript_Item2::
	finditem ITEM_TOXIC_PLATE
	end

