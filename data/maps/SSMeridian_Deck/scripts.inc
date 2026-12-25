SSMeridian_Deck_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SSMeridian_OnTransition
	.byte 0

SSMeridian_OnTransition:
	setflag FLAG_SAGA_HIDE_VESPER_SHIP
	call_if_set FLAG_SYS_GAME_CLEAR, SSMeridian_EventScript_ShowVesper
	setflag FLAG_SAGA_HIDE_PILGRIM
	callnative Saga_CountInfluences
	call_if_ge VAR_RESULT, 3, SSMeridian_EventScript_ShowPilgrim
	end

SSMeridian_EventScript_ShowVesper::
	clearflag FLAG_SAGA_HIDE_VESPER_SHIP
	return

SSMeridian_EventScript_ShowPilgrim::
	clearflag FLAG_SAGA_HIDE_PILGRIM
	return

@ ---------------------------------------------------------------- Linden: legend research
SSMeridian_EventScript_Linden::
	lock
	faceplayer
	callnative Saga_CountInfluences
	goto_if_eq VAR_RESULT, 0, SSMeridian_EventScript_LindenNoLegends
	msgbox SSMeridian_Text_LindenCount, MSGBOX_DEFAULT
SSMeridian_EventScript_LindenNextReward::
	callnative Saga_GetResearchReward
	goto_if_eq VAR_RESULT, ITEM_NONE, SSMeridian_EventScript_LindenHint
	copyvar VAR_0x8009, VAR_RESULT
	copyvar VAR_0x8008, VAR_0x8007
	msgbox gStringVar4, MSGBOX_DEFAULT
	giveitem VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_Release
	copyvar VAR_0x8007, VAR_0x8008
	callnative Saga_TakeResearchReward
	goto SSMeridian_EventScript_LindenNextReward

SSMeridian_EventScript_LindenHint::
	callnative Saga_BufferResonanceHint
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_LindenNoHint
	msgbox SSMeridian_Text_LindenHint, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_LindenNoHint::
	msgbox SSMeridian_Text_LindenNoHint, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_LindenNoLegends::
	msgbox SSMeridian_Text_LindenNoLegends, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_Release::
	closemessage
	release
	end

@ ---------------------------------------------------------------- travel
SSMeridian_EventScript_Captain::
	lock
	faceplayer
#if SAGA_EPISODE > 1
	@ The ports of past episodes are not in this cartridge.
	msgbox SSMeridian_Text_NoPortYet, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
#endif
	message SSMeridian_Text_WhereTo
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, SSMeridian_Text_Kanto, SSMeridian_Text_Hoenn, SSMeridian_Text_Johto, SSMeridian_Text_Beyond, Saga_Text_OptExit
	switch VAR_RESULT
	case 2, SSMeridian_EventScript_ToJohto
	case 3, SSMeridian_EventScript_Beyond
	case 0, SSMeridian_EventScript_ToKanto
	case 1, SSMeridian_EventScript_ToHoenn
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_Beyond::
	callnative Saga_IsEpisodeFinished
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_BeyondLocked
	msgbox SSMeridian_Text_Beyond1, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_BeyondLocked::
	msgbox SSMeridian_Text_BeyondLocked, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_ToKanto::
	call SSMeridian_EventScript_Sail
	warp MAP_VERMILION_CITY, 23, 31
	waitstate
	release
	end

SSMeridian_EventScript_ToHoenn::
	goto_if_set FLAG_SAGA_HOENN_UNLOCKED, SSMeridian_EventScript_SailToHoenn
	goto_if_unset FLAG_SYS_GAME_CLEAR, SSMeridian_EventScript_HoennLocked
	setflag FLAG_SAGA_HOENN_UNLOCKED
	msgbox SSMeridian_Text_HoennFirstTime, MSGBOX_DEFAULT
SSMeridian_EventScript_SailToHoenn::
	call SSMeridian_EventScript_Sail
	warp MAP_LITTLEROOT_TOWN, 16, 12
	waitstate
	release
	end

SSMeridian_EventScript_ToJohto::
	goto_if_set FLAG_SAGA_JOHTO_STARTED, SSMeridian_EventScript_SailToJohto
	setvar VAR_0x8004, REGION_HOENN
	callnative Saga_IsChampionOf
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_JohtoLocked
	msgbox SSMeridian_Text_JohtoFirstTime, MSGBOX_DEFAULT
SSMeridian_EventScript_SailToJohto::
	call SSMeridian_EventScript_Sail
	warp MAP_JOHTO_NEW_BARK, 20, 17
	waitstate
	release
	end

SSMeridian_EventScript_JohtoLocked::
	msgbox SSMeridian_Text_JohtoLocked, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_HoennLocked::
	msgbox SSMeridian_Text_HoennLocked, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_Sail::
	msgbox SSMeridian_Text_SetSail, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	waitse
	return

@ ---------------------------------------------------------------- crew
SSMeridian_EventScript_Medic::
	lock
	faceplayer
	msgbox SSMeridian_Text_Medic, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox SSMeridian_Text_MedicDone, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_StoneCutter::
	lock
	faceplayer
	goto_if_set FLAG_SAGA_GOT_MEGA_RING, SSMeridian_EventScript_StoneShop
	msgbox SSMeridian_Text_StoneCutter, MSGBOX_DEFAULT
	giveitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_Release
	setflag FLAG_SAGA_GOT_MEGA_RING
SSMeridian_EventScript_StoneShop::
	message SSMeridian_Text_StoneShop
	waitmessage
	pokemart SSMeridian_MegaStones
	msgbox SSMeridian_Text_StoneBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

	.align 2
SSMeridian_MegaStones::
	.2byte ITEM_ABOMASITE
	.2byte ITEM_ABSOLITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_AERODACTYLITE
	.2byte ITEM_AGGRONITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_AUDINITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_BARBARACITE
	.2byte ITEM_BAXCALIBRITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_CHANDELURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_CHESNAUGHTITE
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_CRABOMINITE
	.2byte ITEM_DARKRANITE
	.2byte ITEM_DELPHOXITE
	.2byte ITEM_DIANCITE
	.2byte ITEM_DRAGALGITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_DRAMPANITE
	.2byte ITEM_EELEKTROSSITE
	.2byte ITEM_EMBOARITE
	.2byte ITEM_EXCADRITE
	.2byte ITEM_FALINKSITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_FLOETTITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_GLIMMORANITE
	.2byte ITEM_GOLISOPITE
	.2byte ITEM_GOLURKITE
	.2byte ITEM_GRENINJITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_HAWLUCHANITE
	.2byte ITEM_HEATRANITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_KANGASKHANITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_LOPUNNITE
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_MAGEARNITE
	.2byte ITEM_MALAMARITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_MEOWSTICITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_MEWTWONITE_X
	.2byte ITEM_MEWTWONITE_Y
	.2byte ITEM_PIDGEOTITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_PYROARITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_SABLENITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_SCOLIPITE
	.2byte ITEM_SCOVILLAINITE
	.2byte ITEM_SCRAFTINITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_STARAPTITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_TATSUGIRINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_ZERAORITE
	.2byte ITEM_ZYGARDITE
	pokemartlistend

SSMeridian_EventScript_Sailor::
	msgbox SSMeridian_Text_Sailor, MSGBOX_NPC
	end

SSMeridian_EventScript_Vesper::
	msgbox SSMeridian_Text_Vesper, MSGBOX_NPC
	end

@ NPCs read the collection: the pilgrim talks about the strongest combination owned.
SSMeridian_EventScript_Pilgrim::
	lock
	faceplayer
	callnative Saga_GetWorldMood
	switch VAR_RESULT
	case 1, SSMeridian_EventScript_PilgrimBirds
	case 2, SSMeridian_EventScript_PilgrimTower
	case 3, SSMeridian_EventScript_PilgrimWeather
	msgbox SSMeridian_Text_Pilgrim, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_PilgrimBirds::
	msgbox SSMeridian_Text_PilgrimBirds, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_PilgrimTower::
	msgbox SSMeridian_Text_PilgrimTower, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_PilgrimWeather::
	msgbox SSMeridian_Text_PilgrimWeather, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

@ ---------------------------------------------------------------- Meridian Cup
SSMeridian_EventScript_CupHost::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, SSMeridian_EventScript_CupClosed
	buffernumberstring STR_VAR_1, VAR_SAGA_CUP_BEST
	msgbox SSMeridian_Text_CupOffer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SSMeridian_EventScript_Release
	special HealPlayerParty
	cleartrainerflag TRAINER_MERIDIAN_CUP_1
	cleartrainerflag TRAINER_MERIDIAN_CUP_2
	cleartrainerflag TRAINER_MERIDIAN_CUP_3
	msgbox SSMeridian_Text_CupRound1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MERIDIAN_CUP_1, SSMeridian_Text_CupLose1
	msgbox SSMeridian_Text_CupRound2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MERIDIAN_CUP_2, SSMeridian_Text_CupLose2
	msgbox SSMeridian_Text_CupRound3, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MERIDIAN_CUP_3, SSMeridian_Text_CupLose3
	special HealPlayerParty
	addvar VAR_SAGA_CUP_BEST, 1
	buffernumberstring STR_VAR_1, VAR_SAGA_CUP_BEST
	msgbox SSMeridian_Text_CupWon, MSGBOX_DEFAULT
	goto_if_eq VAR_SAGA_CUP_BEST, 1, SSMeridian_EventScript_CupFirstPrize
	goto_if_eq VAR_SAGA_CUP_BEST, 5, SSMeridian_EventScript_CupFifthPrize
	giveitem ITEM_BIG_NUGGET
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_CupFirstPrize::
	giveitem ITEM_ABILITY_PATCH
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_CupFifthPrize::
	giveitem ITEM_MASTER_BALL
	goto SSMeridian_EventScript_Release
SSMeridian_EventScript_CupClosed::
	msgbox SSMeridian_Text_CupClosed, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

@ ---------------------------------------------------------------- text
SSMeridian_Text_Kanto:
	.string "VERMILION, KANTO$"
SSMeridian_Text_Hoenn:
	.string "LITTLEROOT, HOENN$"
SSMeridian_Text_Johto:
	.string "NEW BARK, JOHTO$"
SSMeridian_Text_JohtoLocked:
	.string "CAPITÃO: JOHTO segue as tradições. Lá\n"
	.string "só recebem um CAMPEÃO de HOENN. Vença\l"
	.string "aquela LIGA primeiro.$"
SSMeridian_Text_JohtoFirstTime:
	.string "CAPITÃO: Duas coroas! JOHTO mandou uma\n"
	.string "carta assim que soube.\p"
	.string "O PROF. ELM espera em NEW BARK. Ele diz\n"
	.string "que os rádios estão cantando…$"
SSMeridian_Text_Beyond:
	.string "ALÉM DO MAPA$"
SSMeridian_Text_BeyondLocked:
	.string "CAPITÃO: Depois de JOHTO só há papel em\n"
	.string "branco.\p"
	.string "LINDEN não traça mais uma linha até\n"
	.string "você ser CAMPEÃO das duas regiões.$"
SSMeridian_Text_Beyond1:
	.string "CAPITÃO: CAMPEÃO de três regiões! O\n"
	.string "novo mapa leva a SINNOH.\p"
	.string "É uma viagem só de ida. Termine o que\n"
	.string "quiser aqui e depois salve o jogo.\p"
	.string "O EPISÓDIO 2 vai reconhecer o seu save,\n"
	.string "e toda a sua equipe vai junto!$"
SSMeridian_Text_NoPortYet:
	.string "CAPITÃO: O porto de SINNOH ainda não\n"
	.string "está no mapa. Dê um tempo a LINDEN.$"
SSMeridian_Text_WhereTo:
	.string "CAPITÃO: O S.S. MERIDIAN vai para onde a\n"
	.string "agulha for. Qual é o rumo?$"
SSMeridian_Text_SetSail:
	.string "CAPITÃO: Certo! Segure o chapéu!$"
SSMeridian_Text_HoennLocked:
	.string "CAPITÃO: HOENN é mar bravo.\p"
	.string "Os treinadores de lá começam onde a\n"
	.string "LIGA DE KANTO termina. Vença-a\l"
	.string "primeiro.$"
SSMeridian_Text_HoennFirstTime:
	.string "CAPITÃO: Então é verdade! O CAMPEÃO de\n"
	.string "KANTO, no meu convés!\p"
	.string "PROF. LINDEN perdeu contato com um\n"
	.string "amigo em HOENN, o PROF. BIRCH.\p"
	.string "Ele seguia a mesma linha que VESPER\n"
	.string "procura. Partimos quando você quiser.$"
SSMeridian_Text_LindenNoLegends:
	.string "LINDEN: O mundo está preso a linhas que\n"
	.string "ninguém vê. As lendas as seguram.\p"
	.string "Cada uma que você conquistar vai mudar\n"
	.string "o que você pode fazer, e onde.\p"
	.string "Dizem que ainda cai gelo no verão\n"
	.string "dentro das SEAFOAM ISLANDS.$"
SSMeridian_Text_LindenCount:
	.string "LINDEN: Deixe-me ver a BÚSSOLA…\n"
	.string "{STR_VAR_1} de {STR_VAR_2} lendas\l"
	.string "encontradas!$"
SSMeridian_Text_LindenHint:
	.string "LINDEN: Olhe a agulha! Com os amigos que\n"
	.string "você tem agora, ela aponta para…\p"
	.string "{STR_VAR_1}! Vá até lá e escute.$"
SSMeridian_Text_LindenNoHint:
	.string "LINDEN: A agulha está quieta hoje.\n"
	.string "Novos amigos vão fazê-la se mexer.$"
SSMeridian_Text_Medic:
	.string "MÉDICA: Todos bem com o balanço do mar?\n"
	.string "Deixe-me ver os seus POKéMON.$"
SSMeridian_Text_MedicDone:
	.string "MÉDICA: Novinhos em folha!$"
SSMeridian_Text_Sailor:
	.string "Os CARTÓGRAFOS compraram todos os\n"
	.string "mapas de VERMILION no mês passado.\p"
	.string "Depois queimaram tudo.\n"
	.string "“Desatualizados”, disseram.\l"
	.string "Desatualizados até quando?$"
SSMeridian_Text_Vesper:
	.string "VESPER: Não me olhe assim. Só vim ver\n"
	.string "quem venceu LANCE.\p"
	.string "Nós dois queremos que o mundo aguente.\n"
	.string "Você confia isso às lendas.\p"
	.string "Eu também já confiei. Minha cidade\n"
	.string "ficava bem em cima de uma linha.$"
SSMeridian_Text_Pilgrim:
	.string "Eu sonhei com você. A sua sombra tinha\n"
	.string "asas demais.$"
SSMeridian_Text_PilgrimBirds:
	.string "Gelo, trovão, fogo. As gaivotas não\n"
	.string "pousam mais neste navio.\p"
	.string "Elas se curvam e dão a volta.$"
SSMeridian_Text_PilgrimTower:
	.string "Na minha cidade, uma torre tocou os\n"
	.string "sinos ontem à noite. Todos eles.\p"
	.string "Aquela torre não tem sinos há cento e\n"
	.string "cinquenta anos.$"
SSMeridian_Text_PilgrimWeather:
	.string "Parou de chover em todo lugar ao mesmo\n"
	.string "tempo. Você sentiu?\p"
	.string "Como se o céu esperasse que você\n"
	.string "dissesse algo.$"
SSMeridian_Text_CupClosed:
	.string "A COPA MERIDIAN recebe apenas\n"
	.string "CAMPEÕES. Esperaremos por você.$"
SSMeridian_Text_CupOffer:
	.string "Boas-vindas à COPA MERIDIAN! Três\n"
	.string "batalhas, sem descanso entre elas.\p"
	.string "Os rivais crescem com você. Títulos até\n"
	.string "agora: {STR_VAR_1}. Vamos começar?$"
SSMeridian_Text_CupRound1:
	.string "Primeira rodada: ORIN, que luta na\n"
	.string "chuva!$"
SSMeridian_Text_CupLose1:
	.string "ORIN: Até a chuva está do seu lado!$"
SSMeridian_Text_CupRound2:
	.string "Segunda rodada: TAMSIN, que trouxe o\n"
	.string "sol com ela!$"
SSMeridian_Text_CupLose2:
	.string "TAMSIN: Então é assim que é a sombra.$"
SSMeridian_Text_CupRound3:
	.string "E a final… Hã? A finalista pediu para ser\n"
	.string "anunciada apenas como VESPER.$"
SSMeridian_Text_CupLose3:
	.string "VESPER: Bom. Eu precisava saber que não\n"
	.string "foi sorte.$"
SSMeridian_Text_StoneCutter:
	.string "Eu lapido as pedras que caíram dos\n"
	.string "MERIDIANOS quando eles tremeram.\p"
	.string "Um POKéMON com a pedra certa pode\n"
	.string "MEGAEVOLUIR durante uma batalha.\p"
	.string "Ela responde ao laço de vocês, não a\n"
	.string "mim. Use este anel.$"
SSMeridian_Text_StoneShop:
	.string "Uma pedra para cada parceiro. Qual\n"
	.string "delas chama por você?$"
SSMeridian_Text_StoneBye:
	.string "Na batalha, aperte START antes de\n"
	.string "escolher o golpe.$"
SSMeridian_Text_CupWon:
	.string "CAMPEÃO outra vez! Títulos:\n"
	.string "{STR_VAR_1}. Um prêmio para você!$"

	.align 2

@ ---- the other powers: Z-Moves, Dynamax and Terastal
SSMeridian_EventScript_ZMaster::
	lock
	faceplayer
	goto_if_set FLAG_SAGA_GOT_Z_RING, SSMeridian_EventScript_ZShop
	goto_if_unset FLAG_BADGE04_GET, SSMeridian_EventScript_ZNotYet
	msgbox SSMeridian_Text_ZGift, MSGBOX_DEFAULT
	giveitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_Release
	setflag FLAG_SAGA_GOT_Z_RING
	giveitem ITEM_NORMALIUM_Z
SSMeridian_EventScript_ZShop::
	message SSMeridian_Text_ZShop
	waitmessage
	pokemart SSMeridian_ZCrystals
	msgbox SSMeridian_Text_ZBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_ZNotYet::
	msgbox SSMeridian_Text_ZNotYet, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

	.align 2
SSMeridian_ZCrystals::
	.2byte ITEM_NORMALIUM_Z
	.2byte ITEM_FIRIUM_Z
	.2byte ITEM_WATERIUM_Z
	.2byte ITEM_ELECTRIUM_Z
	.2byte ITEM_GRASSIUM_Z
	.2byte ITEM_ICIUM_Z
	.2byte ITEM_FIGHTINIUM_Z
	.2byte ITEM_POISONIUM_Z
	.2byte ITEM_GROUNDIUM_Z
	.2byte ITEM_FLYINIUM_Z
	.2byte ITEM_PSYCHIUM_Z
	.2byte ITEM_BUGINIUM_Z
	.2byte ITEM_ROCKIUM_Z
	.2byte ITEM_GHOSTIUM_Z
	.2byte ITEM_DRAGONIUM_Z
	.2byte ITEM_DARKINIUM_Z
	.2byte ITEM_STEELIUM_Z
	.2byte ITEM_FAIRIUM_Z
	.2byte ITEM_PIKANIUM_Z
	.2byte ITEM_EEVIUM_Z
	.2byte ITEM_SNORLIUM_Z
	.2byte ITEM_MEWNIUM_Z
	.2byte ITEM_DECIDIUM_Z
	.2byte ITEM_INCINIUM_Z
	.2byte ITEM_PRIMARIUM_Z
	.2byte ITEM_LYCANIUM_Z
	.2byte ITEM_MIMIKIUM_Z
	.2byte ITEM_KOMMONIUM_Z
	.2byte ITEM_TAPUNIUM_Z
	.2byte ITEM_SOLGANIUM_Z
	.2byte ITEM_LUNALIUM_Z
	.2byte ITEM_MARSHADIUM_Z
	.2byte ITEM_ALORAICHIUM_Z
	.2byte ITEM_PIKASHUNIUM_Z
	.2byte ITEM_ULTRANECROZIUM_Z
	pokemartlistend

SSMeridian_EventScript_Dynamax::
	lock
	faceplayer
	goto_if_set FLAG_SAGA_GOT_DYNAMAX_BAND, SSMeridian_EventScript_DynamaxMenu
	goto_if_unset FLAG_BADGE05_GET, SSMeridian_EventScript_DynamaxNotYet
	msgbox SSMeridian_Text_DynamaxGift, MSGBOX_DEFAULT
	giveitem ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_Release
	setflag FLAG_SAGA_GOT_DYNAMAX_BAND
	giveitem ITEM_MAX_MUSHROOMS
	msgbox SSMeridian_Text_DynamaxBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_DynamaxNotYet::
	msgbox SSMeridian_Text_DynamaxNotYet, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_DynamaxMenu::
	message SSMeridian_Text_DynamaxMenu
	waitmessage
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SSMeridian_Text_OptSoup, SSMeridian_Text_OptShop, SSMeridian_Text_OptLeave
	switch VAR_RESULT
	case 0, SSMeridian_EventScript_Soup
	case 1, SSMeridian_EventScript_DynamaxShop
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_DynamaxShop::
	message SSMeridian_Text_DynamaxShop
	waitmessage
	pokemart SSMeridian_DynamaxItems
	msgbox SSMeridian_Text_DynamaxBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

	.align 2
SSMeridian_DynamaxItems::
	.2byte ITEM_MAX_MUSHROOMS
	.2byte ITEM_DYNAMAX_CANDY
	pokemartlistend

SSMeridian_EventScript_Soup::
	checkitem ITEM_MAX_MUSHROOMS
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_NoMushrooms
	msgbox SSMeridian_Text_WhoEats, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, SSMeridian_EventScript_Release
	callnative Saga_CanGigantamax
	goto_if_eq VAR_RESULT, 0, SSMeridian_EventScript_NoGiant
	goto_if_eq VAR_RESULT, 2, SSMeridian_EventScript_AlreadyGiant
	togglegigantamaxfactor VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_NoGiant
	removeitem ITEM_MAX_MUSHROOMS
	playfanfare MUS_OBTAIN_SYMBOL
	message SSMeridian_Text_NowGiant
	waitmessage
	waitfanfare
	waitbuttonpress
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_NoMushrooms::
	msgbox SSMeridian_Text_NoMushrooms, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_NoGiant::
	msgbox SSMeridian_Text_NoGiant, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_AlreadyGiant::
	msgbox SSMeridian_Text_AlreadyGiant, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_Tera::
	lock
	faceplayer
	goto_if_set FLAG_SAGA_GOT_TERA_ORB, SSMeridian_EventScript_TeraChange
	goto_if_unset FLAG_BADGE06_GET, SSMeridian_EventScript_TeraNotYet
	msgbox SSMeridian_Text_TeraGift, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_Release
	setflag FLAG_SAGA_GOT_TERA_ORB
	setflag FLAG_SAGA_TERA_ORB_CHARGED
	msgbox SSMeridian_Text_TeraBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_TeraNotYet::
	msgbox SSMeridian_Text_TeraNotYet, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_TeraChange::
	msgbox SSMeridian_Text_TeraChange, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SSMeridian_EventScript_TeraEnd
	checkmoney 20000
	goto_if_eq VAR_RESULT, FALSE, SSMeridian_EventScript_TeraPoor
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, SSMeridian_EventScript_TeraEnd
	message SSMeridian_Text_TeraWhich
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, SSMeridian_Text_Type0, SSMeridian_Text_Type1, SSMeridian_Text_Type2, SSMeridian_Text_Type3, SSMeridian_Text_Type4, SSMeridian_Text_Type5, SSMeridian_Text_Type6, SSMeridian_Text_Type7, SSMeridian_Text_Type8, SSMeridian_Text_Type9, SSMeridian_Text_Type10, SSMeridian_Text_Type11, SSMeridian_Text_Type12, SSMeridian_Text_Type13, SSMeridian_Text_Type14, SSMeridian_Text_Type15, SSMeridian_Text_Type16, SSMeridian_Text_Type17
	goto_if_ge VAR_RESULT, 18, SSMeridian_EventScript_TeraEnd
	copyvar VAR_0x8005, VAR_RESULT
	callnative Saga_SetTeraType
	removemoney 20000
	playfanfare MUS_OBTAIN_SYMBOL
	message SSMeridian_Text_TeraDone
	waitmessage
	waitfanfare
	waitbuttonpress
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_TeraPoor::
	msgbox SSMeridian_Text_TeraPoor, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_EventScript_TeraEnd::
	msgbox SSMeridian_Text_TeraBye, MSGBOX_DEFAULT
	goto SSMeridian_EventScript_Release

SSMeridian_Text_ZNotYet:
	.string "Eu danço com as ilhas de ALOLA.\n"
	.string "Você ainda ouve só o próprio passo.\p"
	.string "Volte com 4 INSÍGNIAS DE KANTO.$"
SSMeridian_Text_ZGift:
	.string "Ah! Agora você e os seus POKéMON\n"
	.string "respiram juntos. Eu ouço daqui!\p"
	.string "Em ALOLA, quando os dois corações\n"
	.string "batem no mesmo ritmo, nasce um\l"
	.string "GOLPE Z. Leve este anel.$"
SSMeridian_Text_ZShop:
	.string "Um cristal para cada coração.\n"
	.string "Qual deles brilha para você?$"
SSMeridian_Text_ZBye:
	.string "Dê o cristal a um POKéMON que saiba um\n"
	.string "golpe do mesmo tipo.\p"
	.string "Na batalha, aperte START na lista de\n"
	.string "golpes. Uma vez por batalha!$"
SSMeridian_Text_DynamaxNotYet:
	.string "Minhas agulhas medem energia de GALAR.\n"
	.string "Perto de você, elas só tremem.\p"
	.string "Volte com 5 INSÍGNIAS DE KANTO.$"
SSMeridian_Text_DynamaxGift:
	.string "Olhe as agulhas! Elas enlouqueceram!\p"
	.string "Os MERIDIANOS estão soltando energia\n"
	.string "DYNAMAX no mundo todo. Com esta faixa,\l"
	.string "um POKéMON pode ficar GIGANTE!\p"
	.string "Cuidado: a faixa desperta o poder.\n"
	.string "Os LÍDERES também vão usá-lo.$"
SSMeridian_Text_DynamaxMenu:
	.string "Sopa quente, cogumelos vermelhos…\n"
	.string "O que vai ser hoje?$"
SSMeridian_Text_DynamaxShop:
	.string "Direto das ilhas de GALAR!$"
SSMeridian_Text_DynamaxBye:
	.string "Na batalha, aperte START na lista de\n"
	.string "golpes para usar DYNAMAX. Dura três\l"
	.string "turnos!\p"
	.string "Só não funciona se ele estiver com um\n"
	.string "cristal Z ou uma pedra Mega.$"
SSMeridian_Text_WhoEats:
	.string "Com esta sopa, algumas espécies ganham\n"
	.string "o fator GIGANTAMAX. Quem vai provar?$"
SSMeridian_Text_NoMushrooms:
	.string "Sem MAX MUSHROOMS não há sopa! Eu\n"
	.string "vendo alguns, se quiser.$"
SSMeridian_Text_NoGiant:
	.string "Hum… Esta espécie não tem uma forma\n"
	.string "GIGANTAMAX. Guarde o cogumelo.$"
SSMeridian_Text_AlreadyGiant:
	.string "Ele já tem o fator GIGANTAMAX!\n"
	.string "Olhe o tamanho dessa sombra!$"
SSMeridian_Text_NowGiant:
	.string "{STR_VAR_1} tomou tudo!\n"
	.string "Agora ele pode usar GIGANTAMAX!$"
SSMeridian_Text_TeraNotYet:
	.string "Sabe o que há no fundo da maior cratera\n"
	.string "de PALDEA? Cristal. Cristal vivo.\p"
	.string "Volte com 6 INSÍGNIAS DE KANTO e eu\n"
	.string "mostro.$"
SSMeridian_Text_TeraGift:
	.string "Eu trouxe isto da cratera de PALDEA.\n"
	.string "Ele escolhe quem o carrega.\p"
	.string "Viu? Acendeu na sua mão! Com ele, um\n"
	.string "POKéMON brilha como cristal e assume\l"
	.string "o seu TIPO TERA.$"
SSMeridian_Text_TeraChange:
	.string "Eu sei lapidar o TIPO TERA de um\n"
	.string "POKéMON. Custa ¥20000. Quer?$"
SSMeridian_Text_TeraPoor:
	.string "Volte com ¥20000. Cristal é caro!$"
SSMeridian_Text_TeraWhich:
	.string "Que tipo deve brilhar nele?$"
SSMeridian_Text_TeraDone:
	.string "O cristal mudou de cor!\n"
	.string "O TIPO TERA de {STR_VAR_1} mudou!$"
SSMeridian_Text_TeraBye:
	.string "Aperte START na lista de golpes para\n"
	.string "TERASTALIZAR. Depois, um CENTRO\l"
	.string "POKéMON recarrega o orbe.$"
SSMeridian_Text_OptSoup:
	.string "Sopa GIGANTAMAX$"
SSMeridian_Text_OptShop:
	.string "Comprar$"
SSMeridian_Text_OptLeave:
	.string "Sair$"
SSMeridian_Text_Type0:
	.string "NORMAL$"
SSMeridian_Text_Type1:
	.string "LUTADOR$"
SSMeridian_Text_Type2:
	.string "VOADOR$"
SSMeridian_Text_Type3:
	.string "VENENO$"
SSMeridian_Text_Type4:
	.string "TERRA$"
SSMeridian_Text_Type5:
	.string "PEDRA$"
SSMeridian_Text_Type6:
	.string "INSETO$"
SSMeridian_Text_Type7:
	.string "FANTASMA$"
SSMeridian_Text_Type8:
	.string "AÇO$"
SSMeridian_Text_Type9:
	.string "FOGO$"
SSMeridian_Text_Type10:
	.string "ÁGUA$"
SSMeridian_Text_Type11:
	.string "GRAMA$"
SSMeridian_Text_Type12:
	.string "ELÉTRICO$"
SSMeridian_Text_Type13:
	.string "PSÍQUICO$"
SSMeridian_Text_Type14:
	.string "GELO$"
SSMeridian_Text_Type15:
	.string "DRAGÃO$"
SSMeridian_Text_Type16:
	.string "SOMBRIO$"
SSMeridian_Text_Type17:
	.string "FADA$"
