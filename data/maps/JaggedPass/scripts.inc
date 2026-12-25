JaggedPass_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, JaggedPass_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, JaggedPass_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, JaggedPass_OnLoad
	.byte 0

JaggedPass_OnResume:
	setstepcallback STEP_CB_ASH
	call_if_eq VAR_JAGGED_PASS_STATE, 0, JaggedPass_EventScript_CheckHasMagmaEmblem
	end

JaggedPass_EventScript_CheckHasMagmaEmblem::
	checkitem ITEM_MAGMA_EMBLEM
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_SetReadyToOpenHideout
	return

JaggedPass_EventScript_SetReadyToOpenHideout::
	setvar VAR_JAGGED_PASS_STATE, 1
	return

JaggedPass_OnTransition:
	call_if_eq VAR_JAGGED_PASS_ASH_WEATHER, 1, JaggedPass_EventScript_SetWeatherAsh
	end

JaggedPass_EventScript_SetWeatherAsh::
	setweather WEATHER_VOLCANIC_ASH
	doweather
	return

JaggedPass_OnLoad:
	goto_if_le VAR_JAGGED_PASS_STATE, 1, JaggedPass_EventScript_ConcealHideoutEntrance
	end

JaggedPass_EventScript_ConcealHideoutEntrance::
	setmetatile 16, 17, METATILE_Lavaridge_RockWall, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_RockWall, TRUE
	end

JaggedPass_EventScript_OpenMagmaHideout::
	lockall
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	msgbox JaggedPass_Text_BoulderShakingInResponseToEmblem, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 16  @ num shakes
	setvar VAR_0x8007, 3   @ shake delay
	special ShakeCamera
	waitstate
	playse SE_EFFECTIVE
	setmetatile 16, 17, METATILE_Lavaridge_CaveEntrance_Top, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_CaveEntrance_Bottom, FALSE
	special DrawWholeMapView
	delay 30
	setvar VAR_JAGGED_PASS_STATE, 2
	waitse
	releaseall
	end

JaggedPass_EventScript_MagmaHideoutGuard::
	lockall
	goto_if_set FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS, JaggedPass_EventScript_GuardDefeated
	waitse
	playse SE_PIN
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JaggedPass_Text_GruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_JAGGED_PASS, JaggedPass_Text_GruntDefeat
	setflag FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

JaggedPass_EventScript_GuardDefeated::
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JaggedPass_Text_GoWhereverYouWant, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

JaggedPass_EventScript_Eric::
	trainerbattle_single TRAINER_ERIC, JaggedPass_Text_EricIntro, JaggedPass_Text_EricDefeat
	msgbox JaggedPass_Text_EricPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Diana::
	trainerbattle_single TRAINER_DIANA_1, JaggedPass_Text_DianaIntro, JaggedPass_Text_DianaDefeat, JaggedPass_EventScript_RegisterDiana
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_DianaRematch
	msgbox JaggedPass_Text_DianaPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterDiana::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_DianaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DIANA_1
	release
	end

JaggedPass_EventScript_DianaRematch::
	trainerbattle_rematch TRAINER_DIANA_1, JaggedPass_Text_DianaRematchIntro, JaggedPass_Text_DianaRematchDefeat
	msgbox JaggedPass_Text_DianaPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Ethan::
	trainerbattle_single TRAINER_ETHAN_1, JaggedPass_Text_EthanIntro, JaggedPass_Text_EthanDefeat, JaggedPass_EventScript_RegisterEthan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_EthanRematch
	msgbox JaggedPass_Text_EthanPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterEthan::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_EthanRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ETHAN_1
	release
	end

JaggedPass_EventScript_EthanRematch::
	trainerbattle_rematch TRAINER_ETHAN_1, JaggedPass_Text_EthanRematchIntro, JaggedPass_Text_EthanRematchDefeat
	msgbox JaggedPass_Text_EthanPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Julio::
	trainerbattle_single TRAINER_JULIO, JaggedPass_Text_JulioIntro, JaggedPass_Text_JulioDefeat
	msgbox JaggedPass_Text_JulioPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Autumn::
	trainerbattle_single TRAINER_AUTUMN, JaggedPass_Text_AutumnIntro, JaggedPass_Text_AutumnDefeat
	msgbox JaggedPass_Text_AutumnPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_Text_EricIntro:
	.string "O JAGGED PASS do MT. CHIMNEY…\p"
	.string "É isto que eu sempre quis numa\n"
	.string "montanha.\p"
	.string "Este terreno acidentado… Mexe com a\n"
	.string "minha alma!$"

JaggedPass_Text_EricDefeat:
	.string "Perder me deixou amargurado!$"

JaggedPass_Text_EricPostBattle:
	.string "Sim, perdi na batalha…\p"
	.string "Mas, em amor pelas montanhas, eu venço\n"
	.string "você!$"

JaggedPass_Text_DianaIntro:
	.string "Este lugar não é para uma trilha\n"
	.string "qualquer. Nem serve para piquenique.$"

JaggedPass_Text_DianaDefeat:
	.string "Ahhh, não! O chão é acidentado demais…$"

JaggedPass_Text_DianaPostBattle:
	.string "Sabia?\p"
	.string "Tem gente que sobe este caminho\n"
	.string "horrível de bicicleta.$"

JaggedPass_Text_DianaRegister:
	.string "Vai voltar por aqui algum dia? Se voltar,\n"
	.string "quero uma revanche.$"

JaggedPass_Text_DianaRematchIntro:
	.string "Piquenique é divertido em qualquer\n"
	.string "lugar. Igual a POKéMON!$"

JaggedPass_Text_DianaRematchDefeat:
	.string "Só perdi porque o chão é acidentado\n"
	.string "demais!$"

JaggedPass_Text_DianaPostRematch:
	.string "Vou esquecer a derrota e curtir esta\n"
	.string "trilha acidentada.$"

JaggedPass_Text_EthanIntro:
	.string "É difícil andar no JAGGED PASS. É bom\n"
	.string "para treinar.$"

JaggedPass_Text_EthanDefeat:
	.string "Acabou enquanto a gente ainda\n"
	.string "procurava onde pisar…$"

JaggedPass_Text_EthanPostBattle:
	.string "Se eu tivesse uma ACRO BIKE, poderia\n"
	.string "saltar os barrancos.$"

JaggedPass_Text_EthanRegister:
	.string "Quando eu me acostumar com o terreno,\n"
	.string "vou vencer!\p"
	.string "Pode me registrar no seu POKéNAV?$"

JaggedPass_Text_EthanRematchIntro:
	.string "Já me acostumei com o terreno. Agora\n"
	.string "subo cantando.$"

JaggedPass_Text_EthanRematchDefeat:
	.string "Ainda não é fácil batalhar neste chão\n"
	.string "acidentado…$"

JaggedPass_Text_EthanPostRematch:
	.string "Eu devia pegar uma ACRO BIKE com o\n"
	.string "RYDEL, em MAUVILLE CITY…$"

JaggedPass_Text_GruntIntro:
	.string "Ah! O que faz aqui?\p"
	.string "O que eu faço num lugar destes?\p"
	.string "Não é da sua conta!$"

JaggedPass_Text_GruntDefeat:
	.string "Urrrgh…\p"
	.string "Eu devia ter entrado logo no\n"
	.string "ESCONDERIJO…$"

JaggedPass_Text_GoWhereverYouWant:
	.string "Tá, tá bom! Admito: você é forte!\p"
	.string "Não ligue para mim. Vá aonde quiser!$"

JaggedPass_Text_BoulderShakingInResponseToEmblem:
	.string "Oh! Esta pedra treme em resposta ao\n"
	.string "MAGMA EMBLEM!$"

JaggedPass_Text_JulioIntro:
	.string "Aiii! Dá muito medo descer a montanha de\n"
	.string "uma vez!$"

JaggedPass_Text_JulioDefeat:
	.string "Parece que estou me desmontando…$"

JaggedPass_Text_JulioPostBattle:
	.string "Minha bicicleta pulou tanto que estou\n"
	.string "com o traseiro dolorido…$"

JaggedPass_Text_AutumnIntro:
	.string "Subo este morro todo dia. Confio na\n"
	.string "minha força!$"

JaggedPass_Text_AutumnDefeat:
	.string "Hmm… O que deu errado?$"

JaggedPass_Text_AutumnPostBattle:
	.string "O que será aquela pedra estranha um\n"
	.string "pouco mais acima?$"

