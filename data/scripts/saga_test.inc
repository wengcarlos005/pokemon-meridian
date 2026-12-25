@ Entry points for tools/saga/run_checks.py. Not reachable in the game: the harness writes the
@ address of a script to gSagaTestScript (which only exists when NDEBUG is not defined).

Saga_Test_BirdsTeam::
	giveitem ITEM_ANCHOR_COMPASS
	additem ITEM_MASTER_BALL, 20
	givemon SPECIES_ARTICUNO, 60
	givemon SPECIES_ZAPDOS, 60
	givemon SPECIES_MOLTRES, 60
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	closemessage
	release
	end

Saga_Test_Compass::
	goto Saga_EventScript_Compass

Saga_Test_WarpRockTunnel::
	warp MAP_ROCK_TUNNEL_1F, 0
	waitstate
	end

Saga_Test_WarpPowerPlant::
	warp MAP_POWER_PLANT, 0
	waitstate
	end

Saga_Test_WarpVermilion::
	warp MAP_VERMILION_CITY, 0
	waitstate
	end

Saga_Test_WarpLittleroot::
	warp MAP_LITTLEROOT_TOWN, 9, 10
	waitstate
	end

Saga_Test_WarpRoute101::
	warp MAP_ROUTE101, 10, 12
	waitstate
	end

Saga_Test_RegisSeaSky::
	givemon SPECIES_KYOGRE, 150
	givemon SPECIES_LATIOS, 150
	givemon SPECIES_REGICE, 1250
	closemessage
	release
	end

Saga_Test_TrainerKanto::
	trainerbattle_no_intro TRAINER_LEADER_BROCK, Saga_Text_Resting
	release
	end

Saga_Test_TrainerHoenn::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_ROXANNE_1, Saga_Text_Resting
	release
	end

Saga_Test_WarpRoute3::
	warp MAP_ROUTE3, 1, 10
	waitstate
	end

Saga_Test_WarpRoute4::
	setvar VAR_SAGA_CHAPTER, 1
	warp MAP_ROUTE4, 32, 6
	waitstate
	end

Saga_Test_WarpHarbor::
	setvar VAR_SAGA_CHAPTER, 2
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	warp MAP_VERMILION_CITY, 22, 30
	waitstate
	end

Saga_Test_WarpShip::
	setflag FLAG_SYS_GAME_CLEAR
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	end

Saga_Test_Strong::
	givemon SPECIES_REGICE, 1250
	setwildbattle SPECIES_KYOGRE, 100
	dowildbattle
	release
	end

@ Every active power, one legend at a time
Saga_Test_PowersTeam::
	givemon SPECIES_RAIKOU, 60
	givemon SPECIES_ENTEI, 60
	givemon SPECIES_CELEBI, 60
	closemessage
	release
	end

Saga_Test_JirachiDeoxys::
	givemon SPECIES_JIRACHI, 60
	givemon SPECIES_DEOXYS_NORMAL, 60
	givemon SPECIES_LATIAS, 60
	closemessage
	release
	end

Saga_Test_WarpJanice::
	setvar VAR_SAGA_CHAPTER, 1
	warp MAP_ROUTE3, 16, 10
	waitstate
	end

Saga_Test_WarpMansion::
	warp MAP_POKEMON_MANSION_1F, 0
	waitstate
	end

	.align 2

Saga_Test_FadeWhite::
	lockall
	fadescreen FADE_TO_WHITE
	delay 40
	fadescreen FADE_FROM_WHITE
	releaseall
	end

Saga_Test_FadeBlack::
	lockall
	fadescreen FADE_TO_BLACK
	delay 40
	fadescreen FADE_FROM_BLACK
	releaseall
	end

	.align 2

Saga_Test_CupTeam::
	givemon SPECIES_KYOGRE, 400
	givemon SPECIES_RAYQUAZA, 400
	givemon SPECIES_GROUDON, 400
	setflag FLAG_SYS_GAME_CLEAR
	warp MAP_SS_MERIDIAN_DECK, 10, 10
	waitstate
	end

	.align 2

Saga_Test_WarpBirch::
	warp MAP_LITTLEROOT_TOWN, 10, 3
	waitstate
	end

	.align 2

@ Champion of both regions with everything the next episode must keep
Saga_Test_FinishEpisode1::
	givemon SPECIES_ZAPDOS, 190
	givemon SPECIES_BLISSEY, 1250
	additem ITEM_MASTER_BALL, 7
	giveitem ITEM_ANCHOR_COMPASS
	addmoney 123456
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_SYS_GAME_CLEAR
	setflag HOENN_FLAG_GAME_CLEAR
	setflag HOENN_FLAG_BADGE01_GET
	setflag FLAG_SAGA_MET_LINDEN
	setvar VAR_SAGA_CHAPTER, 3
	setvar VAR_SAGA_CUP_BEST, 4
	closemessage
	release
	end

Saga_Test_Save::
	lockall
	special SaveGame
	waitstate
	releaseall
	end

	.align 2

Saga_Test_WarpPallet::
	warp MAP_PALLET_TOWN, 6, 4
	waitstate
	end

Saga_Test_StrongTeam::
	givemon SPECIES_MEWTWO, 600
	setmonmove 0, 0, MOVE_ICE_BEAM
	setmonmove 0, 1, MOVE_ICE_BEAM
	setmonmove 0, 2, MOVE_ICE_BEAM
	setmonmove 0, 3, MOVE_ICE_BEAM
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	additem ITEM_MASTER_BALL, 20
	closemessage
	release
	end

@ Stands in for winning the badges on foot. Run it inside Johto.
Saga_Test_JohtoBadges::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	release
	end

Saga_Test_Heal::
	special HealPlayerParty
	end

Saga_Test_BeatVioletTrainers::
	settrainerflag TRAINER_JOHTO_VIOLET_GYM_1
	settrainerflag TRAINER_JOHTO_VIOLET_GYM_2
	end

Saga_Test_Mega::
	givemon SPECIES_GARDEVOIR, 60, ITEM_GARDEVOIRITE
	additem ITEM_MEGA_RING
	setwildbattle SPECIES_BLISSEY, 60
	dowildbattle
	end

Saga_Test_Vir1::
	warp MAP_VIRIDIAN_CITY, 20, 15
	waitstate
	end

Saga_Test_Vir2::
	warp MAP_VIRIDIAN_CITY, 11, 34
	waitstate
	end

Saga_Test_Vir3::
	warp MAP_ROUTE1, 11, 4
	waitstate
	end

Saga_Test_Vir4::
	warp MAP_ROUTE2, 9, 74
	waitstate
	end

Saga_Test_Vir5::
	warp MAP_VIRIDIAN_CITY, 4, 18
	waitstate
	end

Saga_Test_HoennChampion::
	setflag HOENN_FLAG_GAME_CLEAR
	setflag FLAG_SYS_POKEDEX_GET
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	end

Saga_Test_Hour6::
	fwdtime 6, 20
	end

Saga_Test_Hour12::
	fwdtime 12, 20
	end

Saga_Test_Hour19::
	fwdtime 19, 20
	end

Saga_Test_Hour23::
	fwdtime 23, 20
	end

@ What the masters of the deck ask for, and who can use it
Saga_Test_PowerNpcs::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	addmoney 200000
	givemon SPECIES_CHARIZARD, 60, ITEM_NORMALIUM_Z
	setmonmove 0, 0, MOVE_BODY_SLAM
	setmonmove 0, 1, MOVE_FLAMETHROWER
	setflag FLAG_SYS_GAME_CLEAR
	warp MAP_SS_MERIDIAN_DECK, 4, 10
	waitstate
	end

Saga_Test_ShipDynamax::
	warp MAP_SS_MERIDIAN_DECK, 15, 8
	waitstate
	end

Saga_Test_ShipTera::
	warp MAP_SS_MERIDIAN_DECK, 14, 10
	waitstate
	end

Saga_Test_WildSnorlax::
	setwildbattle SPECIES_SNORLAX, 70
	dowildbattle
	release
	end

@ A Z-Crystal in hand rules out the other powers
Saga_Test_EmptyHand::
	callnative Saga_Test_DropItem
	end

Saga_Test_WinFive::
	incrementgamestat GAME_STAT_TRAINER_BATTLES
	incrementgamestat GAME_STAT_TRAINER_BATTLES
	incrementgamestat GAME_STAT_TRAINER_BATTLES
	incrementgamestat GAME_STAT_TRAINER_BATTLES
	incrementgamestat GAME_STAT_TRAINER_BATTLES
	end

Saga_Test_ThreeHours::
	addtime 0, 3, 0
	warp MAP_JOHTO_ROUTE29, 20, 14
	waitstate
	end

Saga_Test_Lorelei::
	setflag FLAG_SAGA_GOT_DYNAMAX_BAND
	trainerbattle_no_intro TRAINER_ELITE_FOUR_LORELEI, Saga_Test_Text
	msgbox PewterCity_Gym_Text_BrockDefeat, MSGBOX_DEFAULT
	release
	end

Saga_Test_Brock::
	lockall
	msgbox PewterCity_Gym_Text_BrockIntro, MSGBOX_DEFAULT
	msgbox PewterCity_Gym_Text_BrockDefeat, MSGBOX_DEFAULT
	releaseall
	end

Saga_Test_Text:
	.string "Fim.$"
