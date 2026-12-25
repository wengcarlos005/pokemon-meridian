FiveIsland_ResortGorgeous_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FiveIsland_ResortGorgeous_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FiveIsland_ResortGorgeous_OnFrame
	.byte 0

FiveIsland_ResortGorgeous_OnWarp::
	map_script_2 VAR_MAP_SCENE_FIVE_ISLAND_RESORT_GORGEOUS, 1, FiveIsland_ResortGorgeous_EventScript_TurnPlayerNorth
	.2byte 0

FiveIsland_ResortGorgeous_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

FiveIsland_ResortGorgeous_OnFrame::
	map_script_2 VAR_MAP_SCENE_FIVE_ISLAND_RESORT_GORGEOUS, 1, FiveIsland_ResortGorgeous_EventScript_SelphyReturnHomeScene
	.2byte 0

FiveIsland_ResortGorgeous_EventScript_SelphyReturnHomeScene::
	lockall
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox FiveIsland_ResortGorgeous_Text_SelphyThanksYouMayGoNow
	closemessage
	applymovement LOCALID_RESORT_GORGEOUS_SELPHY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	opendoor 39, 8
	waitdooranim
	applymovement LOCALID_RESORT_GORGEOUS_SELPHY, FiveIsland_ResortGorgeous_Movement_SelphyEnterHome
	waitmovement 0
	closedoor 39, 8
	waitdooranim
	removeobject LOCALID_RESORT_GORGEOUS_SELPHY
	clearflag FLAG_HIDE_RESORT_GORGEOUS_INSIDE_SELPHY
	setvar VAR_MAP_SCENE_FIVE_ISLAND_RESORT_GORGEOUS, 2
	releaseall
	end

FiveIsland_ResortGorgeous_Movement_SelphyEnterHome::
	walk_up
	set_invisible
	step_end

FiveIsland_ResortGorgeous_EventScript_SelphysHouseSign::
	msgbox FiveIsland_ResortGorgeous_Text_SelphysHouse, MSGBOX_SIGN
	end

FiveIsland_ResortGorgeous_Text_DaisyIntro::
	.string "Com estas mãos, criarei minha vitória!$"

FiveIsland_ResortGorgeous_Text_DaisyDefeat::
	.string "Que vergonha… Fiquei vermelha…$"

FiveIsland_ResortGorgeous_Text_DaisyPostBattle::
	.string "Ai, não! Minhas tintas se espalharam por\n"
	.string "toda parte!$"

FiveIsland_ResortGorgeous_Text_CelinaIntro::
	.string "Com licença! Estou tentando pintar.\n"
	.string "Saia da minha frente!$"

FiveIsland_ResortGorgeous_Text_CelinaDefeat::
	.string "Que derrota… Está ficando tudo branco…$"

FiveIsland_ResortGorgeous_Text_CelinaPostBattle::
	.string "GILLIAN? Incline um pouco a cabeça…\n"
	.string "Aí! É essa expressão!$"

FiveIsland_ResortGorgeous_Text_RaynaIntro::
	.string "Hmm… O ângulo ainda não está bom…$"

FiveIsland_ResortGorgeous_Text_RaynaDefeat::
	.string "Ah… Meus sentimentos estão azuis…$"

FiveIsland_ResortGorgeous_Text_RaynaPostBattle::
	.string "O céu e o mar… são tão inconstantes.\p"
	.string "Mudam tanto que é difícil retratá-los.$"

FiveIsland_ResortGorgeous_Text_JackiIntro::
	.string "Vim visitar o refúgio de um amigo, se\n"
	.string "quer saber.$"

FiveIsland_ResortGorgeous_Text_JackiDefeat::
	.string "Minha nossa, que força.$"

FiveIsland_ResortGorgeous_Text_JackiPostBattle::
	.string "É um prazer batalhar sem pressa, com a\n"
	.string "brisa do mar.$"

FiveIsland_ResortGorgeous_Text_GillianIntro::
	.string "Penso em mandar fazer uma piscina só\n"
	.string "para POKéMON.$"

FiveIsland_ResortGorgeous_Text_GillianDefeat::
	.string "Minha nossa senhora!$"

FiveIsland_ResortGorgeous_Text_GillianPostBattle::
	.string "Uma piscina seria boa, mas um solário\n"
	.string "seria sublime.$"

FiveIsland_ResortGorgeous_Text_DestinIntro::
	.string "Eu corro bem. Sou muito rápido!$"

FiveIsland_ResortGorgeous_Text_DestinDefeat::
	.string "Ops! Me apressei demais!$"

FiveIsland_ResortGorgeous_Text_DestinPostBattle::
	.string "Quando corro com o vento, parece que\n"
	.string "vou voar!$"

FiveIsland_ResortGorgeous_Text_TobyIntro::
	.string "Digo que esta vida à beira-mar me faz\n"
	.string "muito bem.$"

FiveIsland_ResortGorgeous_Text_TobyDefeat::
	.string "Que choque! Você só pode estar\n"
	.string "brincando.$"

FiveIsland_ResortGorgeous_Text_TobyPostBattle::
	.string "Levar isso tão a sério… Que bobagem.$"

FiveIsland_ResortGorgeous_Text_SelphyThanksYouMayGoNow::
	.string "SELPHY: Obrigada.\p"
	.string "Pode ir agora.$"

FiveIsland_ResortGorgeous_Text_SelphysHouse::
	.string "CASA DE SELPHY$"

