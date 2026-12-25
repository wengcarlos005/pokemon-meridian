LilycoveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_OnLoad
	.byte 0

LilycoveCity_OnTransition:
	setflag FLAG_VISITED_LILYCOVE_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call Common_EventScript_SetupRivalGfxId
	end

LilycoveCity_OnLoad:
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_SetWailmerMetatiles
	end

LilycoveCity_EventScript_SetWailmerMetatiles::
	setmetatile 76, 12, METATILE_Lilycove_Wailmer0, TRUE
	setmetatile 77, 12, METATILE_Lilycove_Wailmer1, TRUE
	setmetatile 76, 13, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 13, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 76, 14, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 77, 14, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 76, 15, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 15, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 77, 16, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 78, 16, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 77, 17, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 78, 17, METATILE_Lilycove_Wailmer3, TRUE
	return

LilycoveCity_EventScript_BerryGentleman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_LILYCOVE_RECEIVED_BERRY, LilycoveCity_EventScript_ReceivedBerry
	msgbox LilycoveCity_Text_BerrySuitsYou, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_CHERI, BERRY_ID_SITRUS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_LILYCOVE_RECEIVED_BERRY
	msgbox LilycoveCity_Text_BecauseYoureTrainer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ReceivedBerry::
	msgbox LilycoveCity_Text_PokeblocksSuitPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man3::
	msgbox LilycoveCity_Text_ContestHallInTown, MSGBOX_NPC
	end

LilycoveCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_GirlAquaGone
	msgbox LilycoveCity_Text_StrangeCaveInCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_GirlAquaGone::
	msgbox LilycoveCity_Text_GoingToMoveDeleterForHMs, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_RichBoy::
	msgbox LilycoveCity_Text_ImFromKanto, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Sailor2AquaGone
	msgbox LilycoveCity_Text_TeamAquaBeenTrainingWailmer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor2AquaGone::
	msgbox LilycoveCity_Text_SomeonePuntedTeamAquaOut, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Woman2AquaGone
	msgbox LilycoveCity_Text_SomeoneStoleMyPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2AquaGone::
	msgbox LilycoveCity_Text_MissingPokemonCameBack, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man2::
	msgbox LilycoveCity_Text_ImArtDealer, MSGBOX_NPC
	end

LilycoveCity_EventScript_ExpertM1::
	msgbox LilycoveCity_Text_SeaRemainsForeverYoung, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertF::
	msgbox LilycoveCity_Text_SixtyYearsAgoHusbandProposed, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertM2::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_ExpertM2AquaGone
	msgbox LilycoveCity_Text_TeamAquaRenovatedCavern, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ExpertM2AquaGone::
	msgbox LilycoveCity_Text_TeamAquaLotGoneForGood, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor1::
	msgbox LilycoveCity_Text_HeardTowerCalledSkyPillar, MSGBOX_NPC
	end

LilycoveCity_EventScript_FatMan::
	msgbox LilycoveCity_Text_SawTallTowerOnRoute131, MSGBOX_NPC
	end

LilycoveCity_EventScript_Man1::
	lockall
	msgbox LilycoveCity_Text_JustArrivedAndSawRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_MAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_Woman1::
	lockall
	msgbox LilycoveCity_Text_HoneymoonVowToSeeRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_WOMAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_CitySign::
	msgbox LilycoveCity_Text_CitySign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ContestHallSign::
	msgbox LilycoveCity_Text_ContestHallSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MotelSign::
	msgbox LilycoveCity_Text_MotelSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MuseumSign::
	lockall
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 0, LilycoveCity_EventScript_MuseumSignNoPaintings
	msgbox LilycoveCity_Text_MuseumSignPlayersExhibit, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_MuseumSignNoPaintings::
	msgbox LilycoveCity_Text_MuseumSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_HarborSignFerryReady
	msgbox LilycoveCity_Text_HarborSignUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSignFerryReady::
	msgbox LilycoveCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_TrainerFanClubSign::
	msgbox LilycoveCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_DepartmentStoreSign::
	msgbox LilycoveCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MoveDeletersHouseSign::
	msgbox LilycoveCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_WailmerTrainerGrunt::
	lockall
	goto_if_set FLAG_MET_WAILMER_TRAINER, LilycoveCity_EventScript_MetWailmerTrainer
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_Text_GetLostMessingUpTraining, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_MET_WAILMER_TRAINER
	releaseall
	end

LilycoveCity_EventScript_MetWailmerTrainer::
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_AquaGrunt1::
	msgbox LilycoveCity_Text_MovedLootIntoHideoutToday, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt2::
	msgbox LilycoveCity_Text_ChanceToDoBigThings, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt3::
	msgbox LilycoveCity_Text_DontGoNearCaveInCove, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt4::
	msgbox LilycoveCity_Text_IfWorldBecomesOurs, MSGBOX_NPC
	end

LilycoveCity_EventScript_Rival::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LilycoveCity_EventScript_May
	goto_if_eq VAR_RESULT, FEMALE, LilycoveCity_EventScript_Brendan
	end

LilycoveCity_EventScript_May::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineMayBattle
	msgbox LilycoveCity_Text_MayWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_SAGA_HOENN_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleMayTreecko
	case 1, LilycoveCity_EventScript_BattleMayTorchic
	case 2, LilycoveCity_EventScript_BattleMayMudkip
	end

LilycoveCity_EventScript_MayAskToBattleAgain::
	msgbox LilycoveCity_Text_MayBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_MayAskToBattle::
	msgbox LilycoveCity_Text_MayShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineMayBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_MayNotRaisingPokemon, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_Brendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineBrendanBattle
	msgbox LilycoveCity_Text_BrendanWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_SAGA_HOENN_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleBrendanTreecko
	case 1, LilycoveCity_EventScript_BattleBrendanTorchic
	case 2, LilycoveCity_EventScript_BattleBrendanMudkip
	end

LilycoveCity_EventScript_BrendanAskToBattleAgain::
	msgbox LilycoveCity_Text_BrendanBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_BrendanAskToBattle::
	msgbox LilycoveCity_Text_BrendanShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineBrendanBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TREECKO, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TORCHIC, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_MUDKIP, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TREECKO, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TORCHIC, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_MUDKIP, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_DefeatedMay::
	msgbox LilycoveCity_Text_MayGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_MayCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_MayPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_PICHU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_CheckFinalBadge::
	goto_if_set FLAG_BADGE08_GET, LilycoveCity_EventScript_HasFinalBadge
	return

LilycoveCity_EventScript_HasFinalBadge::
	setvar VAR_RESULT, TRUE
	return

LilycoveCity_EventScript_MayCollectBadges::
	msgbox LilycoveCity_Text_MayYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_MayBattleFrontier
	msgbox LilycoveCity_Text_MayYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayBattleFrontier::
	msgbox LilycoveCity_Text_MayYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DefeatedBrendan::
	msgbox LilycoveCity_Text_BrendanGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_BrendanCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_BrendanPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_SWABLU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_BrendanCollectBadges::
	msgbox LilycoveCity_Text_BrendanYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_BrendanBattleFrontier
	msgbox LilycoveCity_Text_BrendanYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanBattleFrontier::
	msgbox LilycoveCity_Text_BrendanYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_RivalFlyAway::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 50
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject VAR_LAST_TALKED
	waitfieldeffect FLDEFF_NPCFLY_OUT
	savebgm MUS_DUMMY
	fadedefaultbgm
	setflag FLAG_MET_RIVAL_LILYCOVE
	release
	end

LilycoveCity_EventScript_SchoolKidM::
	lock
	faceplayer
	msgbox LilycoveCity_Text_DoYouKnowAboutBerryBlender, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, LilycoveCity_EventScript_KnowAboutBerryBlender
	call_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DontKnowAboutBerryBlender
	release
	end

LilycoveCity_EventScript_KnowAboutBerryBlender::
	msgbox LilycoveCity_Text_FasterSpinBetterPokeblocks, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DontKnowAboutBerryBlender::
	msgbox LilycoveCity_Text_ExplainBerryBlender, MSGBOX_DEFAULT
	return

LilycoveCity_Text_MayShoppingLetsBattle:
	.string "MAY: Ah, oi! {PLAYER}, também veio fazer\n"
	.string "compras?\p"
	.string "Comprei um monte de BONECOS e\n"
	.string "PÔSTERES.\p"
	.string "Claro que também peguei muitos POKéMON\n"
	.string "e estou criando todos direitinho.\p"
	.string "Na verdade, me preocupa se você está\n"
	.string "criando bem os seus, {PLAYER}.\p"
	.string "Vou batalhar com você para ver seus\n"
	.string "POKéMON, {PLAYER}.$"

LilycoveCity_Text_MayNotRaisingPokemon:
	.string "MAY: Ah, por quê? {PLAYER}, você não tem\n"
	.string "criado seus POKéMON?\p"
	.string "Isso não pega bem para um TREINADOR…$"

LilycoveCity_Text_MayBattleMe:
	.string "MAY: Vamos, batalhe comigo para eu ver\n"
	.string "seus POKéMON!$"

LilycoveCity_Text_MayWontBeBeaten:
	.string "MAY: Os POKéMON que eu criei não vão\n"
	.string "perder para os seus, {PLAYER}!$"

LilycoveCity_Text_MayDefeat:
	.string "… … … … … … … …\p"
	.string "Lembro da nossa batalha na ROTA 103,\n"
	.string "{PLAYER}.\p"
	.string "Aquela batalha ajudou você a ficar tão\n"
	.string "forte, não foi?$"

LilycoveCity_Text_MayGoingBackToLittleroot:
	.string "MAY: Penso em voltar logo para\n"
	.string "LITTLEROOT.\p"
	.string "Peguei um grupo decente de POKéMON, e\n"
	.string "minha POKéDEX vai bem, então vou\l"
	.string "mostrar ao meu pai.$"

LilycoveCity_Text_MayYouGoingToCollectBadges:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Juntar todas as INSÍGNIAS e desafiar a\n"
	.string "LIGA POKéMON?\p"
	.string "Bom, enquanto isso, eu cuido da\n"
	.string "POKéDEX. Vou completá-la antes de\l"
	.string "você!\p"
	.string "Até mais!$"

LilycoveCity_Text_MayYouGoingToPokemonLeague:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Vai desafiar a LIGA POKéMON?\p"
	.string "Ou completar a POKéDEX?\p"
	.string "Posso ter perdido na batalha, mas vou\n"
	.string "completar a POKéDEX antes de você!\p"
	.string "Até mais!$"

LilycoveCity_Text_MayYouGoingToBattleFrontier:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Vai desafiar a FRENTE DE BATALHA?\p"
	.string "Ou completar a POKéDEX?\p"
	.string "Posso ter perdido na batalha, mas vou\n"
	.string "completar a POKéDEX antes de você!\p"
	.string "Até mais!$"

LilycoveCity_Text_BrendanShoppingLetsBattle:
	.string "BRENDAN: Ah, ei, é {PLAYER}.\p"
	.string "Vim fazer um favor para meu pai. Não,\n"
	.string "não vou comprar BONECOS.\p"
	.string "Enfim, há quanto tempo.\p"
	.string "Quer batalhar para ver quem criou\n"
	.string "melhor os POKéMON?$"

LilycoveCity_Text_BrendanNoConfidence:
	.string "BRENDAN: Ah, o que foi? Falta\n"
	.string "confiança?$"

LilycoveCity_Text_BrendanBattleMe:
	.string "BRENDAN: Quer batalhar para ver quem\n"
	.string "criou melhor os POKéMON?$"

LilycoveCity_Text_BrendanWontBeBeaten:
	.string "BRENDAN: Mas você sabe que eu não vou\n"
	.string "perder para {PLAYER}.$"

LilycoveCity_Text_BrendanDefeat:
	.string "Humpf… Você treinou bastante.\p"
	.string "Isso dói um pouco: eu comecei antes de\n"
	.string "você…$"

LilycoveCity_Text_BrendanGoingBackToLittleroot:
	.string "BRENDAN: E-eu pretendo voltar para\n"
	.string "LITTLEROOT.\p"
	.string "Você sabe que ajudo meu pai com a\n"
	.string "POKéDEX. Ela está indo bem, então vou\l"
	.string "mostrar a ele.$"

LilycoveCity_Text_BrendanYouGoingToCollectBadges:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Juntar todas as INSÍGNIAS e desafiar a\n"
	.string "LIGA POKéMON?\p"
	.string "Talvez eu também faça isso…\p"
	.string "Bom, de qualquer forma, força aí!$"

LilycoveCity_Text_BrendanYouGoingToPokemonLeague:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Já que é tão forte, vai desafiar a LIGA\n"
	.string "POKéMON?\p"
	.string "Heh, até eu, se treinar meus POKéMON\n"
	.string "mais um pouco, fico mais forte que você,\l"
	.string "{PLAYER}.\p"
	.string "Bom, de qualquer forma, força aí!$"

LilycoveCity_Text_BrendanYouGoingToBattleFrontier:
	.string "{PLAYER}, o que você vai fazer?\p"
	.string "Vai desafiar a FRENTE DE BATALHA?\p"
	.string "Ou completar a POKéDEX?\p"
	.string "Já que é tão forte, devia pensar na\n"
	.string "FRENTE DE BATALHA.\p"
	.string "Heh, se eu treinar mais um pouco, fico\n"
	.string "mais forte que você, {PLAYER}.\p"
	.string "Talvez eu vá à FRENTE DE BATALHA.\p"
	.string "Bom, de qualquer forma, força aí!$"

LilycoveCity_Text_MovedLootIntoHideoutToday:
	.string "Fufufu…\p"
	.string "Hoje levamos mais coisas roubadas para\n"
	.string "o ESCONDERIJO secreto…\p"
	.string "Q-quem é você?! Eu só falava sozinho!$"

LilycoveCity_Text_ChanceToDoBigThings:
	.string "Sou só um RECRUTA, então não sei o que o\n"
	.string "CHEFE pensa…\p"
	.string "Mas na EQUIPE AQUA vou ter a chance de\n"
	.string "fazer coisas grandes!\p"
	.string "Q-quem é você?! Eu só falava sozinho!$"

LilycoveCity_Text_DontGoNearCaveInCove:
	.string "Ei, você!\p"
	.string "Não chegue perto da caverna da\n"
	.string "enseada!\p"
	.string "Por quê? Não precisa saber! Eu sou\n"
	.string "adulto, então obedeça!$"

LilycoveCity_Text_IfWorldBecomesOurs:
	.string "Se o mundo inteiro for nosso, da EQUIPE\n"
	.string "AQUA, os POKéMON também vão viver mais\l"
	.string "felizes.$"

LilycoveCity_Text_WailmerLeapOutOfWater:
	.string "Isso! WAILMER! Agora salte da água!$"

LilycoveCity_Text_GetLostMessingUpTraining:
	.string "Hein? O que você quer?\p"
	.string "Está atrapalhando o treino. Pode, tipo,\n"
	.string "sumir?$"

LilycoveCity_Text_ContestHallInTown:
	.string "Há um SALÃO DE CONCURSOS POKéMON bem\n"
	.string "aqui nesta cidade.\p"
	.string "Ou seja: POKéMON bem criados vêm de\n"
	.string "todo o país.\p"
	.string "Meu coração se enche de emoção!$"

LilycoveCity_Text_StrangeCaveInCove:
	.string "Viu aquela caverna estranha na\n"
	.string "enseada, no limite da cidade?$"

LilycoveCity_Text_GoingToMoveDeleterForHMs:
	.string "Vou ensinar golpes novos aos meus\n"
	.string "POKéMON para um CONCURSO.\p"
	.string "Então vou ao APAGADOR DE GOLPES para\n"
	.string "fazê-los esquecer os de HM.$"

LilycoveCity_Text_ImFromKanto:
	.string "Vim de KANTO.\p"
	.string "A região de HOENN é linda, com tanta\n"
	.string "água e tanto verde.\p"
	.string "Hein? Espere um pouco…\p"
	.string "Será que há POKéMON raros que só vivem\n"
	.string "aqui?$"

LilycoveCity_Text_TeamAquaBeenTrainingWailmer:
	.string "A EQUIPE AQUA está treinando WAILMER\n"
	.string "na enseada.\p"
	.string "Com eles no caminho, nós, MARINHEIROS,\n"
	.string "não podemos sair para o mar!$"

LilycoveCity_Text_SomeonePuntedTeamAquaOut:
	.string "Ó de bordo, sabia?\p"
	.string "Alguém botou a EQUIPE AQUA para correr!\p"
	.string "Os WAILMER saíram da enseada, e nossos\n"
	.string "barcos podem sair de novo.$"

LilycoveCity_Text_SomeoneStoleMyPokemon:
	.string "Eu cochilava na pousada, ao som das\n"
	.string "ondas…\p"
	.string "Quando roubaram meu POKéMON!\p"
	.string "Quem foi? A EQUIPE AQUA? Foi a EQUIPE\n"
	.string "AQUA?$"

LilycoveCity_Text_MissingPokemonCameBack:
	.string "Meu POKéMON sumido… Voltou sem eu\n"
	.string "perceber!$"

LilycoveCity_Text_ImArtDealer:
	.string "Sou MARCHANDE DE ARTE.\p"
	.string "Compro e vendo belas obras,\n"
	.string "principalmente pinturas.\p"
	.string "Ouvi dizer que o MUSEU daqui expõe\n"
	.string "obras magníficas…$"

LilycoveCity_Text_SeaRemainsForeverYoung:
	.string "Mesmo quando ficamos velhos e\n"
	.string "enrugados, o mar segue jovem, com o\l"
	.string "brilho vivo da vida…\p"
	.string "Fwohoho fwohohohoho…$"

LilycoveCity_Text_SixtyYearsAgoHusbandProposed:
	.string "Foi há sessenta anos que meu marido me\n"
	.string "pediu em casamento aqui. O mar continua\l"
	.string "lindo como sempre.\p"
	.string "Mufufufu mufufufufufu…$"

LilycoveCity_Text_TeamAquaRenovatedCavern:
	.string "Hm, conhece a caverna esquisita desta\n"
	.string "enseada?\p"
	.string "Ela era natural, mas aí veio aquela\n"
	.string "EQUIPE AQUA e fez uma reforma.\p"
	.string "Eles se dizem a “EQUIPE AQUA, amiga da\n"
	.string "natureza”!\p"
	.string "Mas o que fazem e o que dizem não\n"
	.string "combinam nem um pouco!$"

LilycoveCity_Text_TeamAquaLotGoneForGood:
	.string "Aquela caverna da enseada…\p"
	.string "Não reparei logo, mas agora está vazia.\p"
	.string "A EQUIPE AQUA deve ter ido embora de\n"
	.string "vez.$"

LilycoveCity_Text_CitySign:
	.string "LILYCOVE CITY\p"
	.string "“Onde a terra acaba e o mar começa.”$"

LilycoveCity_Text_ContestHallSign:
	.string "SALÃO DE CONCURSOS POKéMON “O ponto\n"
	.string "de encontro dos TREINADORES!”$"

LilycoveCity_Text_MotelSign:
	.string "POUSADA COVE LILY\p"
	.string "“Lembre-se de nós: COVE LILY de\n"
	.string "LILYCOVE.”$"

LilycoveCity_Text_MuseumSign:
	.string "MUSEU DE LILYCOVE\p"
	.string "“Exposição de Obras-Primas POKéMON!”$"

LilycoveCity_Text_MuseumSignPlayersExhibit:
	.string "MUSEU DE LILYCOVE\p"
	.string "“Exposição da Coleção POKéMON de\n"
	.string "{PLAYER}!”$"

LilycoveCity_Text_HarborSignUnderConstruction:
	.string "PORTO DE LILYCOVE CITY\p"
	.string "“A balsa S.S. TIDAL está em construção\n"
	.string "em SLATEPORT CITY.\p"
	.string "“O serviço começa em breve.”$"

LilycoveCity_Text_HarborSign:
	.string "PORTO DE LILYCOVE CITY\p"
	.string "“Aproveite um delicioso cruzeiro na\n"
	.string "balsa S.S. TIDAL.”$"

LilycoveCity_Text_TrainerFanClubSign:
	.string "FÃ-CLUBE DE TREINADORES POKéMON\p"
	.string "Há nomes de TREINADORES rabiscados\n"
	.string "por toda a placa…$"

LilycoveCity_Text_DepartmentStoreSign:
	.string "LOJA DE DEPARTAMENTOS DE LILYCOVE\p"
	.string "“Cheia de ótimos produtos e emoção!\p"
	.string "“O lugar certo para achar o que você\n"
	.string "precisa!”$"

LilycoveCity_Text_MoveDeletersHouseSign:
	.string "CASA DO APAGADOR DE GOLPES\p"
	.string "“Apagamos golpes indesejados.”$"

LilycoveCity_Text_DoYouKnowAboutBerryBlender:
	.string "Conhece a máquina BERRY BLENDER?$"

LilycoveCity_Text_FasterSpinBetterPokeblocks:
	.string "As pessoas precisam trabalhar juntas\n"
	.string "para girá-la mais rápido.\p"
	.string "Quanto mais rápido, melhores os\n"
	.string "{POKEBLOCK}S, pelo que ouvi.$"

LilycoveCity_Text_ExplainBerryBlender:
	.string "Ela serve para fazer um doce chamado\n"
	.string "{POKEBLOCK}.\p"
	.string "Se der um bom {POKEBLOCK} a um POKéMON, a\n"
	.string "condição dele melhora muito.$"

LilycoveCity_Text_HeardTowerCalledSkyPillar:
	.string "Ouvi dizer que há uma torre em algum\n"
	.string "ponto das rotas do mar.\p"
	.string "O nome dela é SKY PILLAR.$"

LilycoveCity_Text_SawTallTowerOnRoute131:
	.string "Vi uma torre bem alta perto da ROTA 131.\p"
	.string "Será que era ela…?$"

LilycoveCity_Text_JustArrivedAndSawRarePokemon:
	.string "Acabamos de chegar em lua de mel.\p"
	.string "E vimos um POKéMON do tipo DRAGÃO\n"
	.string "voando lá no alto.\p"
	.string "POKéMON tão legais vivem na região de\n"
	.string "HOENN?$"

LilycoveCity_Text_HoneymoonVowToSeeRarePokemon:
	.string "Na lua de mel, prometemos ver o máximo\n"
	.string "de POKéMON raros.\p"
	.string "Então adoramos ver um logo na chegada.\p"
	.string "Estamos muito felizes!$"

