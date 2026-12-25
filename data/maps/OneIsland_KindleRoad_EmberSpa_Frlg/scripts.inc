OneIsland_KindleRoad_EmberSpa_Frlg_MapScripts::
	.byte 0

OneIsland_KindleRoad_EmberSpa_EventScript_OldMan::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_WaterWarmsMeToCore, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_EnjoyBowlOfChowder, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan2::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_HotSpringIsTherapeutic, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_OldWoman::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_SeeHowSmoothMySkinIs, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BlackBelt::
	lock
	faceplayer
	famechecker FAMECHECKER_BRUNO, 3
	msgbox OneIsland_KindleRoad_EmberSpa_Text_BrunoVisitsSpaOnOccasion
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM06, OneIsland_KindleRoad_EmberSpa_EventScript_AlreadyGotHM06
	msgbox OneIsland_KindleRoad_EmberSpa_Text_UsedThisToMakeEmberSpa
	giveitem ITEM_HM06
	setflag FLAG_GOT_HM06
	msgbox OneIsland_KindleRoad_EmberSpa_Text_ExplainHM06
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_AlreadyGotHM06::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_ExplainHM06
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_SpaHeal::
	lockall
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox OneIsland_KindleRoad_EmberSpa_Text_WaterExquisiteFullyRefreshed
	setvar VAR_TEMP_1, 1
	releaseall
	end

OneIsland_KindleRoad_EmberSpa_Text_WaterWarmsMeToCore::
	.string "Hm! Haaaaaaaaaaah!\p"
	.string "Aaaah! Que paraíso! A água me aquece\n"
	.string "até a alma!\p"
	.string "Entre também.\p"
	.string "Vá até o meio, relaxe e se aqueça bem!$"

OneIsland_KindleRoad_EmberSpa_Text_EnjoyBowlOfChowder::
	.string "Minha parte favorita do banho vem logo\n"
	.string "depois.\p"
	.string "Tomo uma tigela de sopa para me aquecer\n"
	.string "por dentro também!$"

OneIsland_KindleRoad_EmberSpa_Text_WaterExquisiteFullyRefreshed::
	.string "A água está na temperatura perfeita.\n"
	.string "Que delícia…\p"
	.string "{PLAYER} e os POKéMON recuperaram\n"
	.string "todas as forças!$"

OneIsland_KindleRoad_EmberSpa_Text_HotSpringIsTherapeutic::
	.string "Dizem que mergulhar em águas termais\n"
	.string "faz bem à saúde.$"

OneIsland_KindleRoad_EmberSpa_Text_SeeHowSmoothMySkinIs::
	.string "Olhe o meu rosto. Está vendo como a pele\n"
	.string "é lisa?\p"
	.string "As águas termais deixam minha pele mais\n"
	.string "jovem do que eu.$"

OneIsland_KindleRoad_EmberSpa_Text_BrunoVisitsSpaOnOccasion::
	.string "Depois de um dia de treino, nada supera\n"
	.string "um banho relaxante nas termas.\p"
	.string "O BRUNO, meu veterano, vem às TERMAS de\n"
	.string "vez em quando.\p"
	.string "Vem curar as lesões, dele e dos POKéMON\n"
	.string "dele.$"

OneIsland_KindleRoad_EmberSpa_Text_UsedThisToMakeEmberSpa::
	.string "Águas termais e vulcões andam de mãos\n"
	.string "dadas.\p"
	.string "Fui eu que fiz estas TERMAS EMBER, anos\n"
	.string "atrás.\p"
	.string "Escavei a piscina à mão, numa pedra\n"
	.string "gigantesca.\p"
	.string "Usei isto na época. Acho que posso me\n"
	.string "desfazer dele.$"

OneIsland_KindleRoad_EmberSpa_Text_ExplainHM06::
	.string "Isso quebra pedras como se fossem\n"
	.string "biscoitos.$"

