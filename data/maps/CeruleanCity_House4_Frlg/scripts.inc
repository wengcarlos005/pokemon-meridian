.set REWARD_TYPE, VAR_0x8004
.set REWARD_ITEM, VAR_0x8008

CeruleanCity_House4_Frlg_MapScripts::
	.byte 0

CeruleanCity_House4_EventScript_WonderNewsBerryMan::
	lock
	specialvar REWARD_TYPE, WonderNews_GetRewardInfo
	copyvar REWARD_ITEM, VAR_RESULT
	goto_if_eq REWARD_TYPE, NEWS_REWARD_NONE,       CeruleanCity_House4_EventScript_NoNews
	goto_if_eq REWARD_TYPE, NEWS_REWARD_RECV_SMALL, CeruleanCity_House4_EventScript_Reward_RecvSmall
	goto_if_eq REWARD_TYPE, NEWS_REWARD_RECV_BIG,   CeruleanCity_House4_EventScript_Reward_RecvBig
	goto_if_eq REWARD_TYPE, NEWS_REWARD_WAITING,    CeruleanCity_House4_EventScript_Waiting
	goto_if_eq REWARD_TYPE, NEWS_REWARD_SENT_SMALL, CeruleanCity_House4_EventScript_Reward_SentSmall
	goto_if_eq REWARD_TYPE, NEWS_REWARD_SENT_BIG,   CeruleanCity_House4_EventScript_Reward_SentBig
	goto_if_eq REWARD_TYPE, NEWS_REWARD_AT_MAX,     CeruleanCity_House4_EventScript_AtMax
	end

@ Mystery Gift is not enabled, or the player has no saved Wonder News
CeruleanCity_House4_EventScript_NoNews::
	msgbox CeruleanCity_House4_Text_NothingEntertaining
	release
	end

@ Small reward for receiving Wonder News from friend
CeruleanCity_House4_EventScript_Reward_RecvSmall::
	call CeruleanCity_House4_EventScript_MovementReactionToNews
	msgbox CeruleanCity_House4_Text_NewNewsInformativeHaveThis
	giveitem REWARD_ITEM
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House4_EventScript_NoRoomForBerries
	release
	end

@ Big reward for receiving Wonder News from non-friend source
CeruleanCity_House4_EventScript_Reward_RecvBig::
	call CeruleanCity_House4_EventScript_MovementReactionToNews
	msgbox CeruleanCity_House4_Text_IncredibleNewsHaveBerries
	giveitem REWARD_ITEM, 4
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House4_EventScript_NoRoomForBerries
	release
	end

@ Player has not recently sent Wonder News
CeruleanCity_House4_EventScript_Waiting::
	applymovement LOCALID_WONDER_NEWS_BERRY_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CeruleanCity_House4_Text_WishCouldShareNewsWithOthers
	release
	end

@ Small reward for sending Wonder News every 1-3 times
CeruleanCity_House4_EventScript_Reward_SentSmall::
	call CeruleanCity_House4_EventScript_MovementReactionToNews
	msgbox CeruleanCity_House4_Text_ThanksForSpreadingNewsTakeThis
	giveitem REWARD_ITEM
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House4_EventScript_NoRoomForBerries
	release
	end

@ Big reward for sending Wonder News every 4th time
CeruleanCity_House4_EventScript_Reward_SentBig::
	call CeruleanCity_House4_EventScript_MovementReactionToNews
	msgbox CeruleanCity_House4_Text_MagnificentNewsSpreadHaveBerries
	giveitem REWARD_ITEM, 4
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House4_EventScript_NoRoomForBerries
	release
	end

@ Player has hit reward limit and must wait to receive new rewards
CeruleanCity_House4_EventScript_AtMax::
	applymovement LOCALID_WONDER_NEWS_BERRY_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CeruleanCity_House4_Text_EnjoyingMyselfWithAllSortsOfNews
	release
	end

CeruleanCity_House4_EventScript_MovementReactionToNews::
	playse SE_PIN
	applymovement LOCALID_WONDER_NEWS_BERRY_MAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WONDER_NEWS_BERRY_MAN, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_WONDER_NEWS_BERRY_MAN, Common_Movement_Delay48
	waitmovement 0
	return

CeruleanCity_House4_EventScript_NoRoomForBerries::
	msgbox CeruleanCity_House4_Text_YourBerryPouchIsFull
	release
	end

CeruleanCity_House4_Text_NothingEntertaining::
	.string "Ai, ai… Tempo demais, coisa de menos\n"
	.string "para fazer…\p"
	.string "Será que não acontece nada divertido\n"
	.string "por aí?$"

CeruleanCity_House4_Text_NewNewsInformativeHaveThis::
	.string "Ah! Uma notícia nova!\p"
	.string "Hum…\p"
	.string "Entendi! Foi bem informativo!\p"
	.string "Parabéns por se interessar por\n"
	.string "notícias tão cedo na vida.\p"
	.string "Para agradecer pela notícia, quero que\n"
	.string "fique com isto.$"

CeruleanCity_House4_Text_IncredibleNewsHaveBerries::
	.string "Oh, oh! Es-esta notícia!\p"
	.string "Hum…\p"
	.string "Incrível! Que notícia extraordinária!\p"
	.string "Fazia muito tempo que eu não via uma\n"
	.string "assim!\p"
	.string "Agradeço por me contar. Leve um monte\n"
	.string "de BERRIES!$"

CeruleanCity_House4_Text_WishCouldShareNewsWithOthers::
	.string "É uma pena não dividir esta notícia com\n"
	.string "mais gente…\p"
	.string "Queria poder contar a alguém… Espalhar\n"
	.string "a novidade…$"

CeruleanCity_House4_Text_ThanksForSpreadingNewsTakeThis::
	.string "Ah, você espalhou a notícia por mim?\p"
	.string "Uma boa notícia vale mais quando todo\n"
	.string "mundo fica sabendo.\p"
	.string "Para agradecer, tome isto!$"

CeruleanCity_House4_Text_MagnificentNewsSpreadHaveBerries::
	.string "Você espalhou ainda mais? Magnífico!\p"
	.string "A notícia deve estar feliz de circular\n"
	.string "tanto.\p"
	.string "É, sim!\p"
	.string "Aceite isto como agradecimento, meu e\n"
	.string "da notícia.\p"
	.string "Vou lhe dar mais BERRIES do que de\n"
	.string "costume.$"

CeruleanCity_House4_Text_EnjoyingMyselfWithAllSortsOfNews::
	.string "Estou me divertindo com todo tipo de\n"
	.string "notícia.\p"
	.string "Estou satisfeito! Não vou me entediar\n"
	.string "tão cedo.$"

CeruleanCity_House4_Text_YourBerryPouchIsFull::
	.string "Hum? A sua BERRY POUCH está cheia.\n"
	.string "Então o presente fica para depois.$"

