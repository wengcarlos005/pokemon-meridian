SixIsland_WaterPath_House1_Frlg_MapScripts::
	.byte 0

SixIsland_WaterPath_House1_EventScript_Beauty::
	lock
	faceplayer
	setvar VAR_0x8004, SPECIES_HERACROSS
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, FALSE, SixIsland_WaterPath_House1_EventScript_NoHeracrossInParty
	special GetHeracrossSizeRecordInfo
	msgbox SixIsland_WaterPath_House1_Text_MayIMeasureHeracross
	special ChoosePartyMon
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_ge VAR_RESULT, PARTY_SIZE, SixIsland_WaterPath_House1_EventScript_DontShowMon
	special CompareHeracrossSize
	goto_if_eq VAR_RESULT, 1, SixIsland_WaterPath_House1_EventScript_ShownNonHeracross
	goto_if_eq VAR_RESULT, 2, SixIsland_WaterPath_House1_EventScript_ShownSmallHeracross
	goto_if_eq VAR_RESULT, 3, SixIsland_WaterPath_House1_EventScript_ShownBigHeracross
	goto_if_eq VAR_RESULT, 4, SixIsland_WaterPath_House1_EventScript_ShownTiedHeracross
	release
	end

SixIsland_WaterPath_House1_EventScript_NoHeracrossInParty::
	msgbox SixIsland_WaterPath_House1_Text_LoveItNeedItHeracross
	release
	end

SixIsland_WaterPath_House1_EventScript_DontShowMon::
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownNonHeracross::
	msgbox SixIsland_WaterPath_House1_Text_ThisWontDo
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownSmallHeracross::
	goto_if_unset FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1, SixIsland_WaterPath_House1_EventScript_ShownBigHeracross
	msgbox SixIsland_WaterPath_House1_Text_ItsXSizeYSizeWasBiggest
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownTiedHeracross::
	goto_if_unset FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1, SixIsland_WaterPath_House1_EventScript_ShownBigHeracross
	msgbox SixIsland_WaterPath_House1_Text_ItsXSizeSameAsBefore
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownBigHeracross::
	setflag FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1
	msgbox SixIsland_WaterPath_House1_Text_ItsXSizeDeserveReward
	giveitem ITEM_NEST_BALL
	goto_if_eq VAR_RESULT, FALSE, SixIsland_WaterPath_House1_EventScript_NoRoomForNestBall
	msgbox SixIsland_WaterPath_House1_Text_WantToSeeBiggerOne
	release
	end

SixIsland_WaterPath_House1_EventScript_NoRoomForNestBall::
	msgbox SixIsland_WaterPath_House1_Text_YourBagIsFull
	release
	end

SixIsland_WaterPath_House1_EventScript_SizeRecord::
	lockall
	goto_if_set FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1, SixIsland_WaterPath_House1_EventScript_SizeRecordNonEmpty
	msgbox SixIsland_WaterPath_House1_Text_BlankChartOfSomeSort
	releaseall
	end

SixIsland_WaterPath_House1_EventScript_SizeRecordNonEmpty::
	special GetHeracrossSizeRecordInfo
	msgbox SixIsland_WaterPath_House1_Text_BiggestHeracrossIsXSize
	releaseall
	end

SixIsland_WaterPath_House1_Text_LoveItNeedItHeracross::
	.string "Hera, hera, HERACROSS! Grande e\n"
	.string "brilhante, o rei dos insetos! Amo, quero,\l"
	.string "HERACROSS!$"

SixIsland_WaterPath_House1_Text_MayIMeasureHeracross::
	.string "Iiiiih! É um HERACROSS!\p"
	.string "Por favor, por favor, posso medir o\n"
	.string "tamanho dele?$"

SixIsland_WaterPath_House1_Text_ItsXSizeDeserveReward::
	.string "Iiiih, são {STR_VAR_2}! Nunca vi nada\n"
	.string "igual! Você merece uma recompensa!$"

SixIsland_WaterPath_House1_Text_WantToSeeBiggerOne::
	.string "Quero ver um HERACROSS bem, bem maior\n"
	.string "que esse.\p"
	.string "Ah, como adoro HERACROSS grandes!$"

SixIsland_WaterPath_House1_Text_ItsXSizeSameAsBefore::
	.string "Hein? {STR_VAR_2}… Ah, buu! É igual ao de\n"
	.string "antes.$"

SixIsland_WaterPath_House1_Text_ItsXSizeYSizeWasBiggest::
	.string "Ah, só {STR_VAR_2}. O HERACROSS de\n"
	.string "antes era maior.\p"
	.string "Tinha {STR_VAR_3}, o maior que você já\n"
	.string "me trouxe.$"

SixIsland_WaterPath_House1_Text_ThisWontDo::
	.string "Ah, não! Assim não dá!\p"
	.string "HERACROSS é muito mais forte e legal, e\n"
	.string "tem um chifre lindo!$"

SixIsland_WaterPath_House1_Text_YourBagIsFull::
	.string "Sua BOLSA está cheia. Minha recompensa\n"
	.string "não cabe.$"

SixIsland_WaterPath_House1_Text_BiggestHeracrossIsXSize::
	.string "O maior HERACROSS que já medi até hoje:\p"
	.string "{STR_VAR_3}!$"

SixIsland_WaterPath_House1_Text_BlankChartOfSomeSort::
	.string "É uma tabela em branco.\p"
	.string "Há espaços para anotar algum tipo de\n"
	.string "recorde.$"
