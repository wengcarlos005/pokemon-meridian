LilycoveCity_CoveLilyMotel_2F_MapScripts::
	.byte 0

LilycoveCity_CoveLilyMotel_2F_EventScript_GameDesigner::
	lock
	faceplayer
	call_if_unset FLAG_TEMP_2, LilycoveCity_CoveLilyMotel_2F_EventScript_ShowMeCompletedDex
	call_if_set FLAG_TEMP_2, LilycoveCity_CoveLilyMotel_2F_EventScript_ShowDiploma
	specialvar VAR_RESULT, HasAllHoennMons
	goto_if_eq VAR_RESULT, TRUE, LilycoveCity_CoveLilyMotel_2F_EventScript_AllHoennMonsFanfare
	release
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_ShowMeCompletedDex::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_ShowMeCompletedDex, MSGBOX_DEFAULT
	return

LilycoveCity_CoveLilyMotel_2F_EventScript_AllHoennMonsFanfare::
	setflag FLAG_TEMP_2
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	goto LilycoveCity_CoveLilyMotel_2F_EventScript_ShowDiploma
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_ShowDiploma::
	message LilycoveCity_CoveLilyMotel_2F_Text_FilledPokedexGiveYouThis
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	special Special_ShowDiploma
	release
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_Programmer::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_ImTheProgrammer, MSGBOX_NPC
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_GraphicArtist::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_ImTheGraphicArtist, MSGBOX_NPC
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_FatMan::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_GirlsAreCute, MSGBOX_NPC
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_Woman::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_SeaBreezeTicklesHeart, MSGBOX_NPC
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_GameBoyKid::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_NeverLeaveWithoutGameBoy, MSGBOX_NPC
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_Scott::
	lock
	faceplayer
	goto_if_set FLAG_MET_SCOTT_IN_LILYCOVE, LilycoveCity_CoveLilyMotel_2F_EventScript_MetScott
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_SnoozingPreferBattles, MSGBOX_DEFAULT
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_IN_LILYCOVE
	release
	end

LilycoveCity_CoveLilyMotel_2F_EventScript_MetScott::
	msgbox LilycoveCity_CoveLilyMotel_2F_Text_ContestsDoTakeStrategy, MSGBOX_DEFAULT
	release
	end

LilycoveCity_CoveLilyMotel_2F_Text_ShowMeCompletedDex:
	.string "Eu sou o DESIGNER DO JOGO.\p"
	.string "Ah, é? Está completando uma POKéDEX?\p"
	.string "É difícil, mas não desista.\p"
	.string "Se completar, venha me mostrar.$"

LilycoveCity_CoveLilyMotel_2F_Text_FilledPokedexGiveYouThis:
	.string "Uau! Que demais! É, totalmente demais!\p"
	.string "Esta POKéDEX está completa! Você deve\n"
	.string "amar mesmo os POKéMON!\p"
	.string "Estou impressionado!\p"
	.string "Vou lhe dar algo em reconhecimento a\n"
	.string "esse feito!$"

LilycoveCity_CoveLilyMotel_2F_Text_ImTheProgrammer:
	.string "Eu? Falou comigo? Sou o PROGRAMADOR.\p"
	.string "Como será que são os CAÇA-NÍQUEIS\n"
	.string "daqui?$"

LilycoveCity_CoveLilyMotel_2F_Text_ImTheGraphicArtist:
	.string "Sou o ARTISTA GRÁFICO! Os POKéMON de\n"
	.string "HOENN não são interessantes?$"

LilycoveCity_CoveLilyMotel_2F_Text_GirlsAreCute:
	.string "As meninas de BOIA são fofas, né?\n"
	.string "Batalhar com uma delas…\p"
	.string "Uau, que demais!\p"
	.string "E as GÊMEAS! Não são fofas? Uma\n"
	.string "batalha em dupla com elas…\p"
	.string "Uau, é divertido demais!$"

LilycoveCity_CoveLilyMotel_2F_Text_SeaBreezeTicklesHeart:
	.string "A brisa do mar mexe com meu coração. É\n"
	.string "maravilhoso aqui!$"

LilycoveCity_CoveLilyMotel_2F_Text_NeverLeaveWithoutGameBoy:
	.string "Nunca se sabe quando e onde vão\n"
	.string "desafiar você.\p"
	.string "Por isso nunca saio de casa sem meu\n"
	.string "GAME BOY ADVANCE.$"

LilycoveCity_CoveLilyMotel_2F_Text_SnoozingPreferBattles:
	.string "SCOTT: … … … … … … … … … … Zzz…\p"
	.string "… … … … … Hein?! Ah, desculpe! Eu\n"
	.string "cochilei!\p"
	.string "Vim ver esse tal de CONCURSO POKéMON.\p"
	.string "Admito que parece divertido, mas…\p"
	.string "Pode me chamar de purista: prefiro\n"
	.string "batalhas e TREINADORES durões.\p"
	.string "Mas isso sou eu.\p"
	.string "{PLAYER}, espero que aproveite tudo:\n"
	.string "GINÁSIOS, CONCURSOS, TENDA DE BATALHA,\l"
	.string "o pacote completo!$"

LilycoveCity_CoveLilyMotel_2F_Text_ContestsDoTakeStrategy:
	.string "SCOTT: Acho que é preciso estratégia\n"
	.string "para vencer um CONCURSO.\p"
	.string "Criar estratégias também ajuda a\n"
	.string "melhorar como TREINADOR.$"

