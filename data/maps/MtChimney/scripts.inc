MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	.byte 0

MtChimney_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 1
	end

MtChimney_OnResume:
	setstepcallback STEP_CB_ASH
	end

MtChimney_EventScript_Archie::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieGoStopTeamMagma
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieBusyFighting
	closemessage
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_ArchieGoStopTeamMagma::
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	return

MtChimney_EventScript_ArchieBusyFighting::
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	return

MtChimney_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	waitmovement 0
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, MtChimney_Text_MaxieDefeat
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	fadescreenswapbuffers FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_ARCHIE, 10, 12
	addobject LOCALID_MT_CHIMNEY_ARCHIE
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieApproachPlayerNorth
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieExitNorth
	removeobject LOCALID_MT_CHIMNEY_ARCHIE
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	releaseall
	end

MtChimney_EventScript_ArchieApproachPlayerEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieApproachPlayerNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerNorth
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitNorth
	waitmovement 0
	return

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
.if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end
.else
	hidemoneybox
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end
.endif @ OW_SHOW_ITEM_DESCRIPTIONS


MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_Movement_ArchieApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_ArchieExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_ArchieApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_ArchieExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyAquaGrunt1::
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt2::
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt3::
	msgbox MtChimney_Text_MagmasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_BusyMagmaGrunt1::
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt2::
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt3::
	msgbox MtChimney_Text_YouBetterNotMessWithUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt4::
	msgbox MtChimney_Text_AquasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt5::
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt6::
	msgbox MtChimney_Text_KeepMakingMoreLand, MSGBOX_SIGN
	end

MtChimney_EventScript_MagmaPoochyena::
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	end

MtChimney_EventScript_AquaPoochyena::
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	end

MtChimney_EventScript_MeteoriteMachine::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat, MtChimney_EventScript_DefeatedShelby
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_DefeatedShelby::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_ShelbyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SHELBY_1
	release
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, MtChimney_Text_Grunt1Intro, MtChimney_Text_Grunt1Defeat
	msgbox MtChimney_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sawyer::
	trainerbattle_single TRAINER_SAWYER_1, MtChimney_Text_SawyerIntro, MtChimney_Text_SawyerDefeat, MtChimney_EventScript_SawyerDefeated
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_SawyerRematch
	msgbox MtChimney_Text_SawyerPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_SawyerDefeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_SawyerRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SAWYER_1
	release
	end

MtChimney_EventScript_SawyerRematch::
	trainerbattle_rematch TRAINER_SAWYER_1, MtChimney_Text_SawyerRematchIntro, MtChimney_Text_SawyerRematchDefeat
	msgbox MtChimney_Text_SawyerPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_Text_MeteoriteWillActivateVolcano:
	.string "O poder contido no METEORITE…\p"
	.string "Ampliando-o com esta máquina, a\n"
	.string "atividade vulcânica do MT. CHIMNEY vai\l"
	.string "se intensificar na hora…\p"
	.string "A energia vai crescer no fundo da\n"
	.string "cratera e… Fufufu…$"

MtChimney_Text_MaxieIntro:
	.string "MAXIE: Hm? Quem é você?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Ouvi ARCHIE se queixar de alguém bem\n"
	.string "jovem que se mete nos assuntos da\l"
	.string "EQUIPE AQUA.\p"
	.string "Deve ser você.\p"
	.string "Humpf! Então pensa em interferir com a\n"
	.string "EQUIPE MAGMA?\p"
	.string "Agora escute. Há muito tempo, os seres\n"
	.string "vivos usavam a terra para viver e\l"
	.string "crescer.\p"
	.string "Por isso a terra é o mais importante! É o\n"
	.string "berço de tudo!\p"
	.string "Por isso a EQUIPE MAGMA se dedica a\n"
	.string "aumentar a terra.\p"
	.string "É pelo avanço da humanidade e dos\n"
	.string "POKéMON!\p"
	.string "E para isso precisamos do poder daquilo\n"
	.string "que dorme nesta montanha…\p"
	.string "Oh! Você não precisava saber tanto.\p"
	.string "Mas não importa! Vou ensinar o que\n"
	.string "acontece com quem se mete em nosso\l"
	.string "grande plano!$"

MtChimney_Text_MaxieDefeat:
	.string "O quê?!\p"
	.string "Eu, MAXIE, fui pego de surpresa?!$"

MtChimney_Text_MaxieYouHaventSeenLastOfMagma:
	.string "MAXIE: Mas basta. Desta vez eu recuo.\p"
	.string "Mas não pense que é a última vez que\n"
	.string "verá a EQUIPE MAGMA.\p"
	.string "Fufufu…\p"
	.string "Mesmo sem o METEORITE, se conseguirmos\n"
	.string "aquela ESFERA… Fufufu…$"

MtChimney_Text_TabithaIntro:
	.string "Hehehe!\p"
	.string "Então veio até aqui!\p"
	.string "Mas é tarde demais! Já entreguei ao\n"
	.string "CHEFE o METEORITE de METEOR FALLS!$"

MtChimney_Text_TabithaDefeat:
	.string "Hehehe…\p"
	.string "Mesmo que eu tenha perdido, se nosso\n"
	.string "líder despertar aquela coisa…$"

MtChimney_Text_TabithaPostBattle:
	.string "CHEFE, depressa! Use a energia do\n"
	.string "METEORITE!\p"
	.string "Hehehe…$"

MtChimney_Text_Grunt2Intro:
	.string "Nós da EQUIPE MAGMA trabalhamos pelo\n"
	.string "bem de todos.\p"
	.string "Tipo, se aquela coisa criasse mais\n"
	.string "terra, haveria mais lugar para morar.\p"
	.string "Todos seriam felizes!$"

MtChimney_Text_Grunt2Defeat:
	.string "Hein? Como assim, perdi?$"

MtChimney_Text_Grunt2PostBattle:
	.string "Nosso CHEFE diz: “Isso fará todos\n"
	.string "felizes.”\p"
	.string "Mas por que vivem nos atrapalhando?$"

MtChimney_Text_Grunt1Intro:
	.string "Se houvesse mais terra, eu teria minha\n"
	.string "casa grande!\p"
	.string "Vou construí-la sobre lava endurecida!$"

MtChimney_Text_Grunt1Defeat:
	.string "Meu sonho da casa grande…$"

MtChimney_Text_Grunt1PostBattle:
	.string "Na sua idade, você devia estar\n"
	.string "brincando nas ondas!$"

MtChimney_Text_TeamAquaAlwaysMessingWithPlans:
	.string "Aquela EQUIPE AQUA irritante… Sempre\n"
	.string "estragam nossos planos!$"

MtChimney_Text_MeteoritesPackAmazingPower:
	.string "METEORITES têm um poder incrível!$"

MtChimney_Text_YouBetterNotMessWithUs:
	.string "É melhor não se meter com a gente!\p"
	.string "Queremos despertar aquela coisa para o\n"
	.string "bem de todos!$"

MtChimney_Text_AquasNameSimilar:
	.string "Nós somos a EQUIPE MAGMA!\p"
	.string "Eles são a EQUIPE AQUA!\p"
	.string "Me irrita demais usarem um nome\n"
	.string "parecido com o nosso!$"

MtChimney_Text_DouseThemInFire:
	.string "Isso! Fogo neles!$"

MtChimney_Text_KeepMakingMoreLand:
	.string "Vamos continuar criando mais terra!$"

MtChimney_Text_Bufoh:
	.string "Bufoh!$"

MtChimney_Text_ArchieGoStopTeamMagma:
	.string "ARCHIE: Grr, {PLAYER}! Eu devia ter\n"
	.string "imaginado que você viria!\p"
	.string "Veja com seus olhos o que os fanáticos\n"
	.string "da EQUIPE MAGMA estão fazendo!\p"
	.string "Querem injetar no vulcão o poder do\n"
	.string "METEORITE roubado!\p"
	.string "Isso vai causar uma erupção!$"

MtChimney_Text_ArchieIHaveMyHandsFull:
	.string "ARCHIE: Grrr…\p"
	.string "Quero deter o MAXIE, mas não consigo!\p"
	.string "Estou ocupado com três adversários ao\n"
	.string "mesmo tempo!$"

MtChimney_Text_ArchieThankYou:
	.string "ARCHIE: {PLAYER}! Obrigado!\p"
	.string "Com sua ajuda, impedimos o plano\n"
	.string "destruidor da EQUIPE MAGMA!\p"
	.string "Mas… Você… De que lado está?\p"
	.string "Ah, não importa.\p"
	.string "Vamos continuar vigilantes e\n"
	.string "perseguindo a EQUIPE MAGMA.\p"
	.string "{PLAYER}, vamos nos ver de novo!$"

MtChimney_Text_MagmaOutnumbersUs:
	.string "Droga… Eles são mais numerosos! Não\n"
	.string "damos conta!$"

MtChimney_Text_LessHabitatForWaterPokemon:
	.string "Se aumentarem a terra, haverá menos\n"
	.string "habitat para os POKéMON de ÁGUA!$"

MtChimney_Text_MagmasNameSimilar:
	.string "Nós somos a EQUIPE AQUA!\p"
	.string "Eles são a EQUIPE MAGMA!\p"
	.string "Me dá raiva usarem um nome tão confuso!$"

MtChimney_Text_Bushaa:
	.string "Bushaa!$"

MtChimney_Text_LavaCookiesJust200:
	.string "LAVA COOKIE é a especialidade do MT.\n"
	.string "CHIMNEY.\p"
	.string "Prove um. É só ¥200.$"

MtChimney_Text_ThankYouDear:
	.string "Obrigada, meu bem!$"

MtChimney_Text_YouveNotGotTheMoney:
	.string "Ah, puxa. Sem dinheiro não dá para\n"
	.string "comprar.$"

MtChimney_Text_OhFineThen:
	.string "Ah, tudo bem então.$"

MtChimney_Text_MeteoriteFittedOnMachine:
	.string "Um METEORITE está encaixado numa\n"
	.string "máquina misteriosa…\p"
	.string "Ela parece armazenar energia nele.$"

MtChimney_Text_RemoveTheMeteorite:
	.string "Um METEORITE está encaixado numa\n"
	.string "máquina misteriosa…\p"
	.string "Quer retirar o METEORITE?$"

MtChimney_Text_PlayerRemovedMeteorite:
	.string "{PLAYER} retirou o METEORITE da máquina\n"
	.string "misteriosa.$"

MtChimney_Text_PlayerLeftMeteorite:
	.string "{PLAYER} deixou o METEORITE onde\n"
	.string "estava.$"

MtChimney_Text_MachineMakesNoResponse:
	.string "Esta máquina misteriosa… Não reage de\n"
	.string "forma alguma.$"

MtChimney_Text_RouteSign:
	.string "{DOWN_ARROW} JAGGED PASS LAVARIDGE TOWN À FRENTE$"

MtChimney_Text_ShelbyIntro:
	.string "Estive nas termas e descansei os ossos.\n"
	.string "Agora me sinto forte!$"

MtChimney_Text_ShelbyDefeat:
	.string "Ah, minha nossa. Você é mesmo demais!$"

MtChimney_Text_ShelbyPostBattle:
	.string "Ora, ora, perdi. Já não posso me chamar\n"
	.string "de ESPECIALISTA, posso?$"

MtChimney_Text_ShelbyRegister:
	.string "Obrigado. Foi divertido, como batalhar\n"
	.string "com um neto meu.\p"
	.string "Venha me ver de novo para uma revanche.$"

MtChimney_Text_ShelbyRematchIntro:
	.string "Se unir seu coração ao dos seus\n"
	.string "POKéMON, você pode realizar grandes\l"
	.string "coisas.$"

MtChimney_Text_ShelbyRematchDefeat:
	.string "Ah, minha nossa. Você é mesmo demais!$"

MtChimney_Text_ShelbyPostRematch:
	.string "Talvez seu coração já seja um só com o\n"
	.string "dos seus POKéMON.$"

MtChimney_Text_MelissaIntro:
	.string "Tenho fogo aqui dentro, meu bem. Não\n"
	.string "aguento! Preciso batalhar!$"

MtChimney_Text_MelissaDefeat:
	.string "Uuh, que batalha escaldante!$"

MtChimney_Text_MelissaPostBattle:
	.string "O calor do MT. CHIMNEY me aquece, meu\n"
	.string "bem!$"

MtChimney_Text_SheilaIntro:
	.string "Enfim cheguei ao MT. CHIMNEY. Quero\n"
	.string "batalhar com meu POKéMON!$"

MtChimney_Text_SheilaDefeat:
	.string "Seu jeito de lutar… Parece uma erupção\n"
	.string "do MT. CHIMNEY!$"

MtChimney_Text_SheilaPostBattle:
	.string "Como eu disse, enfim cheguei ao MT.\n"
	.string "CHIMNEY. Seria pena só passear um\l"
	.string "pouco…\p"
	.string "Quero batalhar e comprar COOKIES de\n"
	.string "lembrança.$"

MtChimney_Text_ShirleyIntro:
	.string "Desde que fui às termas, me sinto ótima!\n"
	.string "Com certeza vou vencer!$"

MtChimney_Text_ShirleyDefeat:
	.string "Ai! Fora da água me dá um frio.$"

MtChimney_Text_ShirleyPostBattle:
	.string "Vou ter que mergulhar de novo nas\n"
	.string "termas. Quer vir junto?\p"
	.string "Brincadeira!$"

MtChimney_Text_SawyerIntro:
	.string "Que bela montanha! Cheia de gente\n"
	.string "animada para fazer companhia!$"

MtChimney_Text_SawyerDefeat:
	.string "Ah, você também é puro fogo!$"

MtChimney_Text_SawyerPostBattle:
	.string "Acho que preciso de um mergulho nas\n"
	.string "TERMAS DE LAVARIDGE com o povo daqui!$"

MtChimney_Text_SawyerRegister:
	.string "Gosto de gente fogosa como você. Vou\n"
	.string "registrar você no meu POKéNAV.$"

MtChimney_Text_SawyerRematchIntro:
	.string "Estou feliz, com tanta gente animada\n"
	.string "por perto. Não vou perder!$"

MtChimney_Text_SawyerRematchDefeat:
	.string "Puxa, você continua o mesmo fogo de\n"
	.string "antes!$"

MtChimney_Text_SawyerPostRematch:
	.string "Na verdade, aqui é quente mesmo. Vim com\n"
	.string "roupa demais.$"
