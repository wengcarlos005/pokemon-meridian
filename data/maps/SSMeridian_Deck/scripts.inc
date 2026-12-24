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
	.string "CAPTAIN: JOHTO keeps the old ways.\n"
	.string "They only receive a CHAMPION of\p"
	.string "HOENN. Win that LEAGUE first.$"
SSMeridian_Text_JohtoFirstTime:
	.string "CAPTAIN: Two crowns! JOHTO sent a\n"
	.string "letter as soon as they heard.\p"
	.string "PROF. ELM is waiting in NEW BARK.\n"
	.string "He says the radios are singing…$"
SSMeridian_Text_Beyond:
	.string "BEYOND THE CHART$"
SSMeridian_Text_BeyondLocked:
	.string "CAPTAIN: Past JOHTO there's nothing\n"
	.string "but blank paper, kid.\p"
	.string "LINDEN won't draw another line until\n"
	.string "you're CHAMPION of both regions.$"
SSMeridian_Text_Beyond1:
	.string "CAPTAIN: CHAMPION of three regions!\n"
	.string "The new chart leads to SINNOH.\p"
	.string "It's a one-way course. Finish what\n"
	.string "you want here, then save your game.\p"
	.string "EPISODE 2 will know your file, and\n"
	.string "your whole crew comes along!$"
SSMeridian_Text_NoPortYet:
	.string "CAPTAIN: SINNOH's harbor isn't on the\n"
	.string "chart yet. Give LINDEN some time.$"
SSMeridian_Text_WhereTo:
	.string "CAPTAIN: The S.S. MERIDIAN goes where\n"
	.string "the needle goes. What course?$"
SSMeridian_Text_SetSail:
	.string "CAPTAIN: Aye! Hold on to your hat!$"
SSMeridian_Text_HoennLocked:
	.string "CAPTAIN: HOENN is rough sea, kid.\p"
	.string "Trainers over there start where the\n"
	.string "KANTO LEAGUE ends. Win that first.$"
SSMeridian_Text_HoennFirstTime:
	.string "CAPTAIN: So it's true! The CHAMPION\n"
	.string "of KANTO, on my own deck!\p"
	.string "PROF. LINDEN lost touch with a friend\n"
	.string "in HOENN, a PROF. BIRCH.\p"
	.string "He was following the same line VESPER\n"
	.string "is after. We leave when you say.$"
SSMeridian_Text_LindenNoLegends:
	.string "LINDEN: The world hangs from lines\n"
	.string "nobody can see. Legends hold them.\p"
	.string "Every one you befriend will change\n"
	.string "what you can do, and where.\p"
	.string "They say ice still falls in summer\n"
	.string "inside the SEAFOAM ISLANDS.$"
SSMeridian_Text_LindenCount:
	.string "LINDEN: Let me see the COMPASS…\n"
	.string "{STR_VAR_1} of {STR_VAR_2} legends found!$"
SSMeridian_Text_LindenHint:
	.string "LINDEN: Look at the needle! With the\n"
	.string "friends you have now, it points to…\p"
	.string "{STR_VAR_1}!\n"
	.string "Go there and listen.$"
SSMeridian_Text_LindenNoHint:
	.string "LINDEN: The needle is quiet today.\n"
	.string "New friends will move it again.$"
SSMeridian_Text_Medic:
	.string "MEDIC: Sea legs, everyone? Let me\n"
	.string "take a look at your POKéMON.$"
SSMeridian_Text_MedicDone:
	.string "MEDIC: Good as new!$"
SSMeridian_Text_Sailor:
	.string "The CARTOGRAPHERS bought every map in\n"
	.string "VERMILION last month.\p"
	.string "Then they burned them. “Outdated,”\n"
	.string "they said. Outdated by when?$"
SSMeridian_Text_Vesper:
	.string "VESPER: Don't look at me like that.\n"
	.string "I only came to see who beat LANCE.\p"
	.string "We both want the world to hold. You\n"
	.string "trust the legends to do it.\p"
	.string "I trusted them too, once. My town was\n"
	.string "right on top of a line.$"
SSMeridian_Text_Pilgrim:
	.string "I dreamed of you. You had a shadow\n"
	.string "with too many wings.$"
SSMeridian_Text_PilgrimBirds:
	.string "Ice, thunder, fire. The gulls won't\n"
	.string "land on this ship anymore.\p"
	.string "They bow to it, and fly around.$"
SSMeridian_Text_PilgrimTower:
	.string "In my town a tower rang its bells\n"
	.string "last night. All of them.\p"
	.string "That tower has had no bells for a\n"
	.string "hundred and fifty years.$"
SSMeridian_Text_PilgrimWeather:
	.string "It stopped raining everywhere at the\n"
	.string "same time. Did you feel it?\p"
	.string "As if the sky were waiting for you\n"
	.string "to say something.$"
SSMeridian_Text_CupClosed:
	.string "The MERIDIAN CUP welcomes CHAMPIONS\n"
	.string "only. We shall wait for you.$"
SSMeridian_Text_CupOffer:
	.string "Welcome to the MERIDIAN CUP!\n"
	.string "Three battles, no rest between them.\p"
	.string "Rivals grow with you. Titles so far:\n"
	.string "{STR_VAR_1}. Shall we begin?$"
SSMeridian_Text_CupRound1:
	.string "Round one: ORIN, who fights in the\n"
	.string "rain!$"
SSMeridian_Text_CupLose1:
	.string "ORIN: Even the rain is on your side!$"
SSMeridian_Text_CupRound2:
	.string "Round two: TAMSIN, who brought the\n"
	.string "sun with her!$"
SSMeridian_Text_CupLose2:
	.string "TAMSIN: So that is how shade feels.$"
SSMeridian_Text_CupRound3:
	.string "And the final… Oh? The finalist chose\n"
	.string "to be announced only as VESPER.$"
SSMeridian_Text_CupLose3:
	.string "VESPER: Good. I needed to know it\n"
	.string "wasn't luck.$"
SSMeridian_Text_StoneCutter:
	.string "I cut stones that fell from the\n"
	.string "MERIDIANS when they shook.\p"
	.string "A POKéMON holding the right one can\n"
	.string "MEGA EVOLVE for a single battle.\p"
	.string "It answers to a bond, not to me.\n"
	.string "Wear this ring.$"
SSMeridian_Text_StoneShop:
	.string "One stone for each partner.\n"
	.string "Which one calls to you?$"
SSMeridian_Text_StoneBye:
	.string "In battle, press START before\n"
	.string "choosing a move.$"
SSMeridian_Text_CupWon:
	.string "CHAMPION once more!\n"
	.string "Titles: {STR_VAR_1}. A prize for you!$"

	.align 2
