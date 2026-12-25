SootopolisCity_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_Gym_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_Gym_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_Gym_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_Gym_1F_OnTransition
	.byte 0

SootopolisCity_Gym_1F_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	end

SootopolisCity_Gym_1F_OnResume:
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

SootopolisCity_Gym_1F_OnLoad:
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_StopCheckingStairs::
	return

SootopolisCity_Gym_1F_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, SootopolisCity_Gym_1F_EventScript_FallThroughIce
	.2byte 0

SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_FallThroughIce::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, SootopolisCity_Gym_1F_Movement_FallThroughIce
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_SOOTOPOLIS_CITY_GYM_B1F
	waitstate
	end

SootopolisCity_Gym_1F_Movement_FallThroughIce:
	set_invisible
	step_end

SootopolisCity_Gym_1F_EventScript_Juan::
	trainerbattle_single TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanIntro, SootopolisCity_Gym_1F_Text_JuanDefeat, SootopolisCity_Gym_1F_EventScript_JuanDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_Gym_1F_EventScript_JuanRematch
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2
	goto_if_unset FLAG_BADGE06_GET, SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge
	msgbox SootopolisCity_Gym_1F_Text_JuanPostBattle, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanDefeated::
	message SootopolisCity_Gym_1F_Text_ReceivedRainBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	call SootopolisCity_Gym_1F_EventScript_GiveWaterPulse
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SootopolisCity_Gym_1F_Text_RegisteredJuan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_JUAN_MATCH_CALL
	release
	end

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	release
	end

SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge::
	msgbox SootopolisCity_Gym_1F_Text_GoGetFortreeBadge, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanRematch::
	trainerbattle_rematch_double TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanPreRematch, SootopolisCity_Gym_1F_Text_JuanRematchDefeat, SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons
	msgbox SootopolisCity_Gym_1F_Text_JuanPostRematch, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory
	msgbox SootopolisCity_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox SootopolisCity_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_GymStatueCertified::
	msgbox SootopolisCity_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_EventScript_GymStatue::
	msgbox SootopolisCity_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_Text_GymGuideAdvice:
	.string "E aí! Tudo bem, futuro CAMPEÃO\n"
	.string "{PLAYER}?\p"
	.string "JUAN, o LÍDER de SOOTOPOLIS, é mestre\n"
	.string "em POKéMON de ÁGUA.\p"
	.string "E, para chegar até ele, um chão de gelo\n"
	.string "vai atrapalhar o caminho…\p"
	.string "Escute, sinto muito, mas é só essa a\n"
	.string "dica que tenho.\p"
	.string "O resto do caminho é por sua conta!$"

SootopolisCity_Gym_1F_Text_GymGuidePostVictory:
	.string "Uau! Você venceu até o JUAN, que diziam\n"
	.string "ser o melhor de toda HOENN!\p"
	.string "Certo! Veja seu CARTÃO DE TREINADOR.\p"
	.string "Se já tem todas as INSÍGNIAS, está\n"
	.string "pronto para desafiar a LIGA POKéMON!$"

SootopolisCity_Gym_1F_Text_JuanIntro:
	.string "Permita-me perguntar. Você sabia? Ah,\n"
	.string "não devo fazer mistério.\p"
	.string "Fui eu que ensinei a WALLACE tudo o que\n"
	.string "há para saber sobre POKéMON.\p"
	.string "Certa vez, abri mão do posto de LÍDER.\p"
	.string "No meu lugar, confiei o GINÁSIO a\n"
	.string "WALLACE.\p"
	.string "Porém, um forte motivo me fez voltar.\p"
	.string "Ah, mas chega de conversa. Vamos\n"
	.string "começar nossa batalha?\p"
	.string "Por favor, testemunhe nossa arte.\p"
	.string "Uma grande ilusão de água esculpida por\n"
	.string "mim e pelos POKéMON!$"

@ NOTE: This defeat text actually causes a buffer overflow. It's about 50 bytes too long for
@ the gDisplayedStringBattle buffer that it's put into, and it stomps all over the gBattleTextBuffs
@ after, as well as the otherwise unused array after that. One wonders if that's the reason for
@ the existence of that unused array of ints.
SootopolisCity_Gym_1F_Text_JuanDefeat:
	.string "Ahahaha, excelente! Muito bem, a vitória\n"
	.string "é sua.\p"
	.string "Sinto em você o brilho de um talento que\n"
	.string "tudo superará.\p"
	.string "Porém, comparado a mim, ou mesmo a\n"
	.string "WALLACE, falta-lhe elegância.\p"
	.string "Talvez eu deva lhe emprestar minha\n"
	.string "roupa?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Hahaha, é brincadeira!\p"
	.string "Em vez das minhas roupas, sua\n"
	.string "recompensa será esta: a RAIN BADGE!$"

SootopolisCity_Gym_1F_Text_ReceivedRainBadge:
	.string "{PLAYER} recebeu a RAIN BADGE de JUAN.$"

SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis:
	.string "Com a RAIN BADGE, todos os seus\n"
	.string "POKéMON obedecerão a cada ordem sua.\p"
	.string "Ela também permite usar o golpe de HM\n"
	.string "WATERFALL para subir paredes de água.\p"
	.string "E, para que nunca esqueça a batalha que\n"
	.string "travamos, leve isto…$"

SootopolisCity_Gym_1F_Text_ExplainWaterPulse:
	.string "O TM que lhe dei contém WATER PULSE.\p"
	.string "Ele às vezes confunde o alvo com ondas\n"
	.string "ultrassônicas.\p"
	.string "… … … … … …$"

SootopolisCity_Gym_1F_Text_RegisteredJuan:
	.string "O LÍDER JUAN foi registrado no POKéNAV.$"

SootopolisCity_Gym_1F_Text_JuanPostBattle:
	.string "Quem reuniu todas as INSÍGNIAS de\n"
	.string "HOENN deve seguir para o destino final.\p"
	.string "A LIGA POKéMON.\p"
	.string "Viaje até o extremo leste de HOENN, à\n"
	.string "ilha EVER GRANDE.\p"
	.string "Lá você encontrará a LIGA POKéMON.$"

SootopolisCity_Gym_1F_Text_GoGetFortreeBadge:
	.string "Resta apenas uma INSÍGNIA a obter em\n"
	.string "HOENN.\p"
	.string "Se deseja desafiar a LIGA POKéMON,\n"
	.string "precisa conquistar a última, no GINÁSIO\l"
	.string "de FORTREE.$"

SootopolisCity_Gym_1F_Text_GymStatue:
	.string "GINÁSIO POKéMON DE SOOTOPOLIS CITY$"

SootopolisCity_Gym_1F_Text_GymStatueCertified:
	.string "GINÁSIO POKéMON DE SOOTOPOLIS CITY\p"
	.string "TREINADORES APROVADOS POR JUAN:\n"
	.string "{PLAYER}$"

SootopolisCity_Gym_1F_Text_JuanPreRematch:
	.string "JUAN: Ah, este GINÁSIO tinha voltado à\n"
	.string "serenidade de sempre…\p"
	.string "Mas nosso jovem tufão voltou para nos\n"
	.string "pôr à prova!\p"
	.string "Pois bem, com toda a certeza!\p"
	.string "Terei prazer em dançar com você\n"
	.string "quantas vezes quiser!$"

SootopolisCity_Gym_1F_Text_JuanRematchDefeat:
	.string "Ahahaha, a vitória é sua! Você me\n"
	.string "venceu de novo!$"

SootopolisCity_Gym_1F_Text_JuanPostRematch:
	.string "JUAN: Se eu o convidasse para ser meu\n"
	.string "aprendiz, com certeza recusaria.\p"
	.string "Eu gostaria de lhe dar meu casaco de\n"
	.string "presente.\p"
	.string "Mas recusaria também. Imagino que sim.\p"
	.string "E isso é um sinal claro de nobreza!$"

SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons:
	.string "JUAN: Ah, este GINÁSIO tinha voltado à\n"
	.string "serenidade de sempre…\p"
	.string "Mas nosso jovem tufão voltou para nos\n"
	.string "pôr à prova!\p"
	.string "Pois bem, com toda a certeza! Terei\n"
	.string "prazer em dançar com você…\p"
	.string "Ah, não, não, não. Você só tem um\n"
	.string "POKéMON.\p"
	.string "Eu gostaria que voltasse com dois ou\n"
	.string "mais POKéMON, por favor.$"

