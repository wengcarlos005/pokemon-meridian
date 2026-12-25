ViridianForest_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianForest_OnTransition
	.byte 0

ViridianForest_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_FOREST
	end

ViridianForest_EventScript_Youngster::
	msgbox ViridianForest_Text_FriendsItchingToBattle, MSGBOX_NPC
	end

ViridianForest_EventScript_Boy::
	msgbox ViridianForest_Text_RanOutOfPokeBalls, MSGBOX_NPC
	end

ViridianForest_EventScript_TrainerTips1::
	msgbox ViridianForest_Text_AvoidGrassyAreasWhenWeak, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips2::
	msgbox ViridianForest_Text_UseAntidoteForPoison, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips3::
	msgbox ViridianForest_Text_ContactOakViaPCToRatePokedex, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips4::
	msgbox ViridianForest_Text_CantCatchOwnedMons, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips5::
	msgbox ViridianForest_Text_WeakenMonsBeforeCapture, MSGBOX_SIGN
	end

ViridianForest_EventScript_ExitSign::
	msgbox ViridianForest_Text_LeavingViridianForest, MSGBOX_SIGN
	end

ViridianForest_EventScript_Rick::
	trainerbattle_single TRAINER_BUG_CATCHER_RICK, ViridianForest_Text_RickIntro, ViridianForest_Text_RickDefeat
	msgbox ViridianForest_Text_RickPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Doug::
	trainerbattle_single TRAINER_BUG_CATCHER_DOUG, ViridianForest_Text_DougIntro, ViridianForest_Text_DougDefeat
	msgbox ViridianForest_Text_DougPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Sammy::
	trainerbattle_single TRAINER_BUG_CATCHER_SAMMY, ViridianForest_Text_SammyIntro, ViridianForest_Text_SammyDefeat
	msgbox ViridianForest_Text_SammyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Anthony::
	trainerbattle_single TRAINER_BUG_CATCHER_ANTHONY, ViridianForest_Text_AnthonyIntro, ViridianForest_Text_AnthonyDefeat
	msgbox ViridianForest_Text_AnthonyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Charlie::
	trainerbattle_single TRAINER_BUG_CATCHER_CHARLIE, ViridianForest_Text_CharlieIntro, ViridianForest_Text_CharlieDefeat
	msgbox ViridianForest_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Text_FriendsItchingToBattle::
	.string "Vim com uns amigos capturar POKéMON do\n"
	.string "tipo BUG!\p"
	.string "Estão todos loucos para batalhar!$"

ViridianForest_Text_RickIntro::
	.string "Ei! Você tem POKéMON! Vamos lá! Batalha!$"

ViridianForest_Text_RickDefeat::
	.string "Não! CATERPIE não aguentou!$"

ViridianForest_Text_RickPostBattle::
	.string "Shh! Assim você espanta os insetos.\n"
	.string "Outra hora, tá?$"

ViridianForest_Text_DougIntro::
	.string "Ô! Quem é TREINADOR não foge da raia!$"

ViridianForest_Text_DougDefeat::
	.string "Hã? Acabaram os meus POKéMON!$"

ViridianForest_Text_DougPostBattle::
	.string "Que droga! Vou capturar uns mais\n"
	.string "fortes!$"

ViridianForest_Text_SammyIntro::
	.string "Ei, espere! Por que tanta pressa?$"

ViridianForest_Text_SammyDefeat::
	.string "Desisto! Você joga bem!$"

ViridianForest_Text_SammyPostBattle::
	.string "Às vezes dá para achar coisas no chão.\p"
	.string "Estou procurando o que deixei cair.\n"
	.string "Você me ajuda?$"

ViridianForest_Text_AnthonyIntro::
	.string "Posso ser pequeno, mas não venha pegar\n"
	.string "leve comigo!$"

ViridianForest_Text_AnthonyDefeat::
	.string "Ah, não. Deu tudo errado.$"

ViridianForest_Text_AnthonyPostBattle::
	.string "Perdi parte da minha mesada…$"

ViridianForest_Text_CharlieIntro::
	.string "Você sabia que os POKéMON evoluem?$"

ViridianForest_Text_CharlieDefeat::
	.string "Ah! Perdi!$"

ViridianForest_Text_CharliePostBattle::
	.string "POKéMON do tipo BUG evoluem rápido. São\n"
	.string "muito divertidos!$"

ViridianForest_Text_RanOutOfPokeBalls::
	.string "Eu estava jogando POKé BALLS para\n"
	.string "capturar POKéMON, e elas acabaram.\p"
	.string "É por isso que POKé BALL nunca é demais.$"

ViridianForest_Text_AvoidGrassyAreasWhenWeak::
	.string "DICAS DE TREINADOR\p"
	.string "Se os seus POKéMON estão fracos e você\n"
	.string "quer evitar batalhas, fique longe da\l"
	.string "grama alta!$"

ViridianForest_Text_UseAntidoteForPoison::
	.string "Contra veneno, use ANTIDOTE! À venda\n"
	.string "nas LOJAS POKéMON!$"

ViridianForest_Text_ContactOakViaPCToRatePokedex::
	.string "DICAS DE TREINADOR\p"
	.string "Fale com o PROF. OAK pelo PC para ele\n"
	.string "avaliar a sua POKéDEX!$"

ViridianForest_Text_CantCatchOwnedMons::
	.string "DICAS DE TREINADOR\p"
	.string "Não dá para capturar um POKéMON que já\n"
	.string "é de alguém.\p"
	.string "Jogue POKé BALLS só em POKéMON\n"
	.string "selvagens!$"

ViridianForest_Text_WeakenMonsBeforeCapture::
	.string "DICAS DE TREINADOR\p"
	.string "Enfraqueça o POKéMON antes de tentar a\n"
	.string "captura!\p"
	.string "Com saúde, ele pode escapar!$"

ViridianForest_Text_LeavingViridianForest::
	.string "SAÍDA DE VIRIDIAN FOREST PEWTER CITY\n"
	.string "À FRENTE$"

