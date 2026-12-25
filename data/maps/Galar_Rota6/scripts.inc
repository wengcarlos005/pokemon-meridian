Galar_Rota6_MapScripts::
	.byte 0

Galar_Rota6_EventScript_Sign1::
	msgbox Galar_Rota6_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota6_EventScript_Sign1_Text::
	.string "ROTA 6\p"
	.string "Escadarias no deserto. Oeste: STOW$"

Galar_Rota6_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA6_T1, Galar_Rota6_EventScript_T1_Intro, Galar_Rota6_EventScript_T1_Lose
	msgbox Galar_Rota6_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T1_Intro::
	.string "Rápido, antes que comece a chover!$"

Galar_Rota6_EventScript_T1_Lose::
	.string "Choveu em cima de mim.$"

Galar_Rota6_EventScript_T1_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Galar_Rota6_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA6_T2, Galar_Rota6_EventScript_T2_Intro, Galar_Rota6_EventScript_T2_Lose
	msgbox Galar_Rota6_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T2_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Galar_Rota6_EventScript_T2_Lose::
	.string "É bonito e bate forte!$"

Galar_Rota6_EventScript_T2_After::
	.string "Posso só fazer um carinho nele?$"

Galar_Rota6_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA6_T3, Galar_Rota6_EventScript_T3_Intro, Galar_Rota6_EventScript_T3_Lose
	msgbox Galar_Rota6_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T3_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Galar_Rota6_EventScript_T3_Lose::
	.string "Todinho seu.$"

Galar_Rota6_EventScript_T3_After::
	.string "Guarde bem. Eu dou pouco.$"

Galar_Rota6_EventScript_Item1::
	finditem ITEM_SOFT_SAND
	end

Galar_Rota6_EventScript_Item2::
	finditem ITEM_HEAT_ROCK
	end

Galar_Rota6_EventScript_TaleCaraLiss1::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_TALE_CARALISS1, Galar_Rota6_EventScript_TaleCaraLiss1_Done
	msgbox Galar_Rota6_EventScript_TaleCaraLiss1_Text, MSGBOX_DEFAULT
	checkitem ITEM_FOSSILIZED_BIRD, 1
	goto_if_eq VAR_RESULT, FALSE, Galar_Rota6_EventScript_TaleCaraLiss1_Later
	msgbox Galar_Rota6_EventScript_TaleCaraLiss1_Mid, MSGBOX_DEFAULT
	givemon SPECIES_DRACOZOLT, 739
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Rota6_EventScript_TaleCaraLiss1_Got0
	waitmessage
	waitfanfare
	givemon SPECIES_ARCTOZOLT, 739
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Rota6_EventScript_TaleCaraLiss1_Got1
	waitmessage
	waitfanfare
	removeitem ITEM_FOSSILIZED_BIRD, 1
	setflag FLAG_GALAR_TALE_CARALISS1
Galar_Rota6_EventScript_TaleCaraLiss1_Done::
	msgbox Galar_Rota6_EventScript_TaleCaraLiss1_After, MSGBOX_DEFAULT
	release
	end

Galar_Rota6_EventScript_TaleCaraLiss1_Later::
	msgbox Galar_Rota6_EventScript_TaleCaraLiss1_LaterText, MSGBOX_DEFAULT
	release
	end

Galar_Rota6_EventScript_TaleCaraLiss1_Text::
	.string "CARA LISS: Eu misturo fósseis até dar\n"
	.string "certo! Ou até dar errado, o que também é\l"
	.string "ciência!\p"
	.string "Você tem um FÓSSIL AVE? O resto eu\n"
	.string "completo.$"

Galar_Rota6_EventScript_TaleCaraLiss1_Mid::
	.string "CARA LISS: Metade daqui, metade dali...\n"
	.string "BZZZT! Saíram DOIS!$"

Galar_Rota6_EventScript_TaleCaraLiss1_LaterText::
	.string "CARA LISS: Procure um FÓSSIL AVE por\n"
	.string "aí, nesta rota mesmo!$"

Galar_Rota6_EventScript_TaleCaraLiss1_After::
	.string "CARA LISS: Ele tem a cabeça para o lado\n"
	.string "certo? Mais ou menos? ÓTIMO!$"

Galar_Rota6_EventScript_TaleCaraLiss1_Got0::
	.string "{PLAYER} recebeu DRACOZOLT!$"

Galar_Rota6_EventScript_TaleCaraLiss1_Got1::
	.string "{PLAYER} recebeu ARCTOZOLT!$"

Galar_Rota6_EventScript_TaleCaraLiss2::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_TALE_CARALISS2, Galar_Rota6_EventScript_TaleCaraLiss2_Done
	msgbox Galar_Rota6_EventScript_TaleCaraLiss2_Text, MSGBOX_DEFAULT
	checkitem ITEM_FOSSILIZED_FISH, 1
	goto_if_eq VAR_RESULT, FALSE, Galar_Rota6_EventScript_TaleCaraLiss2_Later
	msgbox Galar_Rota6_EventScript_TaleCaraLiss2_Mid, MSGBOX_DEFAULT
	givemon SPECIES_DRACOVISH, 739
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Rota6_EventScript_TaleCaraLiss2_Got0
	waitmessage
	waitfanfare
	givemon SPECIES_ARCTOVISH, 739
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Rota6_EventScript_TaleCaraLiss2_Got1
	waitmessage
	waitfanfare
	removeitem ITEM_FOSSILIZED_FISH, 1
	setflag FLAG_GALAR_TALE_CARALISS2
Galar_Rota6_EventScript_TaleCaraLiss2_Done::
	msgbox Galar_Rota6_EventScript_TaleCaraLiss2_After, MSGBOX_DEFAULT
	release
	end

Galar_Rota6_EventScript_TaleCaraLiss2_Later::
	msgbox Galar_Rota6_EventScript_TaleCaraLiss2_LaterText, MSGBOX_DEFAULT
	release
	end

Galar_Rota6_EventScript_TaleCaraLiss2_Text::
	.string "Eu sou assistente da CARA LISS. Ela\n"
	.string "misturou tudo de novo...\p"
	.string "Se você tiver um FÓSSIL PEIXE, eu tento\n"
	.string "fazer direito. Prometo tentar.$"

Galar_Rota6_EventScript_TaleCaraLiss2_Mid::
	.string "Muito bem... Alinhando... Ops. BZZZT! Dois\n"
	.string "de novo!$"

Galar_Rota6_EventScript_TaleCaraLiss2_LaterText::
	.string "Deve ter um FÓSSIL PEIXE na ÁREA\n"
	.string "SELVAGEM.$"

Galar_Rota6_EventScript_TaleCaraLiss2_After::
	.string "Eles respiram melhor na água. E de\n"
	.string "cabeça para baixo.$"

Galar_Rota6_EventScript_TaleCaraLiss2_Got0::
	.string "{PLAYER} recebeu DRACOVISH!$"

Galar_Rota6_EventScript_TaleCaraLiss2_Got1::
	.string "{PLAYER} recebeu ARCTOVISH!$"

