MtEmber_Exterior_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MtEmber_Exterior_OnLoad
	.byte 0

MtEmber_Exterior_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_MT_EMBER_EXTERIOR
	call_if_eq VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 2, MtEmber_Exterior_EventScript_RocketsFaceDown
	end

MtEmber_Exterior_EventScript_RocketsFaceDown::
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT1, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT2, MOVEMENT_TYPE_FACE_DOWN
	return

MtEmber_Exterior_OnLoad::
	call_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_OpenCave
	end

MtEmber_Exterior_EventScript_OpenCave::
	setmetatile 42, 39, METATILE_MtEmber_CaveEntrance, 0
	return

MtEmber_Exterior_EventScript_Grunt1::
	lock
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_Grunt1Defeated
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_BattleGrunt1
	msgbox MtEmber_Exterior_Text_WellTryDiggingHere
	release
	end

MtEmber_Exterior_EventScript_Grunt1Defeated::
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt1::
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	msgbox MtEmber_Exterior_Text_Grunt1Intro
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_Text_Grunt1Defeat
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

MtEmber_Exterior_EventScript_DefeatedBothGrunts::
	msgbox MtEmber_Exterior_Text_WellRegroupDontStepInsideThere
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_EMBER_GRUNT1
	removeobject LOCALID_MT_EMBER_GRUNT2
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

MtEmber_Exterior_EventScript_Grunt2::
	lock
	faceplayer
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedGrunt2
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_BattleGrunt2
	msgbox MtEmber_Exterior_Text_YoureInTheWayGetLost
	closemessage
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MtEmber_Exterior_EventScript_DefeatedGrunt2::
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt2::
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	msgbox MtEmber_Exterior_Text_Grunt2Intro
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_Text_Grunt2Defeat
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

MtEmber_Exterior_EventScript_RocketPasswordScene::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox MtEmber_Exterior_Text_PunchedThroughAtLast
	message MtEmber_Exterior_Text_WhatsPasswordAgain
	waitmessage
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_QuestionMark
	waitmovement 0
	waitbuttonpress
	msgbox MtEmber_Exterior_Text_FirstPasswordGoldeen
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call MtEmber_Exterior_EventScript_RocketsFaceDown
	msgbox MtEmber_Exterior_Text_SnoopsBeenListeningIn
	setvar VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 2
	releaseall
	end

MtEmber_Exterior_EventScript_Logan::
	trainerbattle_single TRAINER_PKMN_RANGER_LOGAN, MtEmber_Exterior_Text_LoganIntro, MtEmber_Exterior_Text_LoganDefeat
	msgbox MtEmber_Exterior_Text_LoganPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Beth::
	trainerbattle_single TRAINER_PKMN_RANGER_BETH, MtEmber_Exterior_Text_BethIntro, MtEmber_Exterior_Text_BethDefeat
	msgbox MtEmber_Exterior_Text_BethPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Jocelyn::
	trainerbattle_single TRAINER_CRUSH_GIRL_JOCELYN, MtEmber_Exterior_Text_JocelynIntro, MtEmber_Exterior_Text_JocelynDefeat
	msgbox MtEmber_Exterior_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

Text_ExplosionTeach::
	.string "Já imaginou se este vulcão entrasse em\n"
	.string "erupção?\p"
	.string "A explosão seria o nosso fim. Não é\n"
	.string "aterrorizante?\p"
	.string "Já que estamos com medo, quer que eu\n"
	.string "ensine EXPLOSION?$"

Text_ExplosionDeclined::
	.string "É, tem razão. É aterrorizante demais.$"

Text_ExplosionWhichMon::
	.string "Que coragem terrível!\p"
	.string "Qual POKéMON vai aprender EXPLOSION?$"

Text_ExplosionTaught::
	.string "Usar EXPLOSION em cima deste vulcão…\p"
	.string "Que emoção aterrorizante!$"

MtEmber_Exterior_Text_WellTryDiggingHere::
	.string "Por aqui. Vamos tentar cavar aqui.\p"
	.string "O tesouro de que os ADMINS falam deve\n"
	.string "estar neste lugar.$"

MtEmber_Exterior_Text_YoureInTheWayGetLost::
	.string "O que…? Você está atrapalhando. Suma.$"

MtEmber_Exterior_Text_PunchedThroughAtLast::
	.string "Ufa, enfim abrimos caminho. Vamos à\n"
	.string "caça ao tesouro!$"

MtEmber_Exterior_Text_WhatsPasswordAgain::
	.string "Todo tesouro que acharmos vai para o\n"
	.string "DEPÓSITO, entendido?\p"
	.string "…Ah, e quais são as senhas? As do\n"
	.string "DEPÓSITO ROCKET.$"

MtEmber_Exterior_Text_FirstPasswordGoldeen::
	.string "O quê, esqueceu a senha? Na verdade,\n"
	.string "são duas.\p"
	.string "A primeira é “GOLDEEN need log.”\p"
	.string "E a segunda é…$"

MtEmber_Exterior_Text_SnoopsBeenListeningIn::
	.string "Ei! Tem alguém ouvindo a nossa\n"
	.string "conversa!$"

MtEmber_Exterior_Text_Grunt1Intro::
	.string "Você estava escutando a gente, não é?$"

MtEmber_Exterior_Text_Grunt1Defeat::
	.string "Hein, o quê?$"

MtEmber_Exterior_Text_Grunt1PostBattle::
	.string "Por que você tinha que ganhar?$"

MtEmber_Exterior_Text_Grunt2Intro::
	.string "Quer meter a mão no nosso tesouro? Nem\n"
	.string "sonhe!$"

MtEmber_Exterior_Text_Grunt2Defeat::
	.string "Espere! Mas como?$"

MtEmber_Exterior_Text_Grunt2PostBattle::
	.string "Faça o favor de ter amnésia e esquecer\n"
	.string "tudo que ouviu!$"

MtEmber_Exterior_Text_WellRegroupDontStepInsideThere::
	.string "Que prejuízo… Vamos ter que nos\n"
	.string "reorganizar.\p"
	.string "Você! Nem pense em pôr o pé aqui dentro!\p"
	.string "Se tem amor à vida, nem pense nisso!$"

MtEmber_Exterior_Text_LoganIntro::
	.string "Vulcão ativo é aquele que está em\n"
	.string "erupção, ou quase.$"

MtEmber_Exterior_Text_LoganDefeat::
	.string "Ufa… Que calor! Meu suor entrou em\n"
	.string "erupção!$"

MtEmber_Exterior_Text_LoganPostBattle::
	.string "Dizem que há mais de 1.500 vulcões\n"
	.string "ativos no mundo.\p"
	.string "Só de pensar neles, já fico quente e\n"
	.string "derretido por dentro!$"

MtEmber_Exterior_Text_BethIntro::
	.string "Sabe como se formam as cavernas dentro\n"
	.string "dos vulcões?$"

MtEmber_Exterior_Text_BethDefeat::
	.string "Atchah! Que habilidade chocante!$"

MtEmber_Exterior_Text_BethPostBattle::
	.string "Quando a superfície da lava endurece e\n"
	.string "o magma escorre lá de dentro, ficam as\l"
	.string "cavernas.$"

MtEmber_Exterior_Text_JocelynIntro::
	.string "Estou treinando para curar meu coração\n"
	.string "partido…\p"
	.string "Pelo menos o corpo ficou mais forte!\n"
	.string "Hi-yah!$"

MtEmber_Exterior_Text_JocelynDefeat::
	.string "Acho que exagerei…$"

MtEmber_Exterior_Text_JocelynPostBattle::
	.string "Seu jeito de batalhar me lembra o cara\n"
	.string "que me largou…$"

