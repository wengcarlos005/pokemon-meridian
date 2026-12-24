@ World influence of legendary Pokemon: ANCHOR COMPASS menu, powers and resonances.
@ Data: src/data/saga/influence_events.h  Code: src/saga_influence.c

Saga_EventScript_NewInfluence::
	lockall
	callnative Saga_BufferNewInfluence
	playfanfare MUS_OBTAIN_TMHM
	message Saga_Text_NewInfluence
	waitmessage
	waitfanfare
	waitbuttonpress
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_NewInfluenceSleeping
	msgbox Saga_Text_InfluenceDescription, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_NewInfluenceSleeping::
	msgbox Saga_Text_InfluenceSleeping, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_CompassTrembles::
	lockall
	playse SE_PIN
	msgbox Saga_Text_CompassTrembles, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_Close::
	closemessage
	releaseall
	end

@ ---------------------------------------------------------------- compass
Saga_EventScript_Compass::
	lockall
	callnative Saga_CountInfluences
	message Saga_Text_CompassMenu
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_OptListen, Saga_Text_OptPowers, Saga_Text_OptArchive, Saga_Text_OptChallenge, Saga_Text_OptExit
	switch VAR_RESULT
	case 0, Saga_EventScript_Listen
	case 1, Saga_EventScript_Powers
	case 2, Saga_EventScript_Archive
	case 3, Saga_EventScript_Challenge
	goto Saga_EventScript_Close

Saga_EventScript_Challenge::
	message Saga_Text_ChallengeAsk
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 1, DYN_MULTICHOICE_CB_NONE, Saga_Text_Easy, Saga_Text_Normal, Saga_Text_Hard
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Saga_EventScript_Close
	copyvar VAR_SAGA_DIFFICULTY, VAR_RESULT @ same order as enum DifficultyLevel
	playse SE_PIN
	msgbox Saga_Text_ChallengeSet, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_Listen::
	callnative Saga_PrepareResonance
	goto_if_eq VAR_RESULT, 1, Saga_EventScript_ResonanceBattle
	goto_if_eq VAR_RESULT, 2, Saga_EventScript_ResonanceScript
	msgbox Saga_Text_NothingHere, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_ResonanceScript::
	closemessage
	callnative ScrCmd_saga_callresonance

Saga_EventScript_ResonanceBattle::
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8009, 0
	copyvar VAR_0x8008, VAR_0x8004
	setvar VAR_0x8004, 1  @ vertical shake
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	copyvar VAR_0x8004, VAR_0x8008
	callnative Saga_PrepareResonance
	message gStringVar4
	waitmessage
	waitbuttonpress
	closemessage
	setwildbattle SPECIES_MEW, 5 @ replaced by the next line
	callnative Saga_CreateResonanceMon
	copyvar VAR_0x8008, VAR_0x8004
	dowildbattle
	copyvar VAR_0x8004, VAR_0x8008
	callnative Saga_FinishResonance
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Saga_EventScript_Close
	msgbox Saga_Text_LegendLeft, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_Powers::
	callnative Saga_PushPowers
	goto_if_eq VAR_RESULT, 0, Saga_EventScript_NoPowers
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Saga_EventScript_Close
	closemessage
	callnative ScrCmd_saga_jumptopower
	goto Saga_EventScript_Close

Saga_EventScript_NoPowers::
	msgbox Saga_Text_NoPowers, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_Archive::
	message Saga_Text_ArchiveRegion
	waitmessage
	dynmultipush Saga_Text_Kanto, REGION_KANTO
	dynmultipush Saga_Text_Johto, REGION_JOHTO
	dynmultipush Saga_Text_Hoenn, REGION_HOENN
	dynmultipush Saga_Text_Sinnoh, REGION_SINNOH
	dynmultipush Saga_Text_Unova, REGION_UNOVA
	dynmultipush Saga_Text_Kalos, REGION_KALOS
	dynmultipush Saga_Text_Alola, REGION_ALOLA
	dynmultipush Saga_Text_Galar, REGION_GALAR
	dynmultipush Saga_Text_Paldea, REGION_PALDEA
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Saga_EventScript_Close
	copyvar VAR_0x8006, VAR_RESULT
Saga_EventScript_ArchiveList::
	callnative Saga_PushArchive
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Saga_EventScript_Archive
	callnative Saga_BufferArchiveEntry
	switch VAR_RESULT
	case 0, Saga_EventScript_EntryUnknown
	case 1, Saga_EventScript_EntrySeen
	case 3, Saga_EventScript_EntrySleeping
	message Saga_Text_InfluenceEntry
	goto Saga_EventScript_EntryWait
Saga_EventScript_EntryUnknown::
	message Saga_Text_EntryUnknown
	goto Saga_EventScript_EntryWait
Saga_EventScript_EntrySeen::
	message Saga_Text_EntrySeen
	goto Saga_EventScript_EntryWait
Saga_EventScript_EntrySleeping::
	message Saga_Text_InfluenceSleeping
Saga_EventScript_EntryWait::
	waitmessage
	waitbuttonpress
	goto Saga_EventScript_ArchiveList

@ ---------------------------------------------------------------- powers
Saga_EventScript_PowerHiddenPulse::
	playse SE_THUNDER
	callnative Saga_PowerHiddenPulse
	goto_if_eq VAR_RESULT, 0, Saga_EventScript_PulseNothing
	msgbox Saga_Text_PulseFound, MSGBOX_DEFAULT
	goto Saga_EventScript_Close
Saga_EventScript_PulseNothing::
	msgbox Saga_Text_PulseNothing, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerBarrier::
	playse SE_M_BARRIER
	callnative Saga_PowerToggleBarrier
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_BarrierDown
	msgbox Saga_Text_BarrierUp, MSGBOX_DEFAULT
	goto Saga_EventScript_Close
Saga_EventScript_BarrierDown::
	msgbox Saga_Text_BarrierDown, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerThunderTrail::
	playse SE_THUNDER
	setvar VAR_0x8006, 0
	setvar VAR_0x8009, 0
Saga_EventScript_ThunderTrailLoop::
	callnative Saga_PowerThunderTrail
	call_if_eq VAR_RESULT, TRUE, Saga_EventScript_ThunderTrailShow
	addvar VAR_0x8006, 1
	goto_if_lt VAR_0x8006, ROAMER_COUNT, Saga_EventScript_ThunderTrailLoop
	goto_if_ne VAR_0x8009, 0, Saga_EventScript_Close
	msgbox Saga_Text_TrailNothing, MSGBOX_DEFAULT
	goto Saga_EventScript_Close
Saga_EventScript_ThunderTrailShow::
	msgbox Saga_Text_TrailFound, MSGBOX_DEFAULT
	setvar VAR_0x8009, 1
	return

Saga_EventScript_PowerRoar::
	playmoncry SPECIES_ENTEI, CRY_MODE_ROAR_1
	waitmoncry
	callnative Saga_PowerVolcanicRoar
	msgbox Saga_Text_Roar, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerBreathOfTime::
	callnative Saga_PowerBreathOfTime
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Resting
	playse SE_M_MORNING_SUN
	msgbox Saga_Text_BreathOfTime, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_Resting::
	msgbox Saga_Text_Resting, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerSkyRoute::
	callnative Saga_CanTakeSkyRoute
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_NotHere
	closemessage
	fadescreen FADE_TO_BLACK
	callnative Saga_PowerSkyRoute
	waitstate
	releaseall
	end

Saga_EventScript_NotHere::
	msgbox Saga_Text_NotHere, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerDeluge::
	callnative Saga_IsOutdoors
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_NotHere
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmoncry
	setweather WEATHER_DOWNPOUR
	doweather
	msgbox Saga_Text_Deluge, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerScorchedLand::
	callnative Saga_IsOutdoors
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_NotHere
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	waitmoncry
	setweather WEATHER_DROUGHT
	doweather
	msgbox Saga_Text_ScorchedLand, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerClearSkies::
	callnative Saga_IsOutdoors
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_NotHere
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	setweather WEATHER_SUNNY
	doweather
	msgbox Saga_Text_ClearSkies, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerAnomaly::
	playse SE_M_TELEPORT
	callnative Saga_PowerAnomaly
	msgbox Saga_Text_Anomaly, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_PowerWish::
	callnative Saga_CheckWishReady
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Resting
	message Saga_Text_WishAsk
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_WishHealth, Saga_Text_WishFortune, Saga_Text_WishGift
	switch VAR_RESULT
	case 0, Saga_EventScript_WishHealth
	case 1, Saga_EventScript_WishFortune
	case 2, Saga_EventScript_WishGift
	goto Saga_EventScript_Close
Saga_EventScript_WishHealth::
	callnative Saga_SpendWish
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox Saga_Text_WishHealthDone, MSGBOX_DEFAULT
	goto Saga_EventScript_Close
Saga_EventScript_WishFortune::
	callnative Saga_SpendWish
	callnative Saga_WishMoney
	playse SE_SHOP
	msgbox Saga_Text_WishFortuneDone, MSGBOX_DEFAULT
	goto Saga_EventScript_Close
Saga_EventScript_WishGift::
	callnative Saga_WishItem
	copyvar VAR_0x8009, VAR_RESULT
	giveitem VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Close
	callnative Saga_SpendWish
	goto Saga_EventScript_Close

@ ---------------------------------------------------------------- Celebi: Pokemon Mansion before the fire
Saga_EventScript_MansionBeforeTheFire::
	copyvar VAR_0x8008, VAR_0x8004
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox Saga_Text_Past1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	fadescreenswapbuffers FADE_TO_WHITE
	delay 40
	fadescreenswapbuffers FADE_FROM_WHITE
	msgbox Saga_Text_Past2, MSGBOX_DEFAULT
	message Saga_Text_PastQuestion
	waitmessage
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_PastTell, Saga_Text_PastSilent
	call_if_eq VAR_RESULT, 0, Saga_EventScript_PastTell
	call_if_ne VAR_RESULT, 0, Saga_EventScript_PastSilent
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	delay 40
	fadescreenswapbuffers FADE_FROM_WHITE
	msgbox Saga_Text_PastReturn, MSGBOX_DEFAULT
	giveitem ITEM_BERSERK_GENE
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Close
	copyvar VAR_0x8004, VAR_0x8008
	callnative Saga_FinishResonance
	goto Saga_EventScript_Close
Saga_EventScript_PastTell::
	msgbox Saga_Text_PastTold, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return
Saga_EventScript_PastSilent::
	msgbox Saga_Text_PastKept, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------- Mew: the last pages of the diaries
Saga_EventScript_LastDiary::
	copyvar VAR_0x8008, VAR_0x8004
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	msgbox Saga_Text_Diary1, MSGBOX_DEFAULT
	waitmoncry
	msgbox Saga_Text_Diary2, MSGBOX_DEFAULT
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Close
	copyvar VAR_0x8004, VAR_0x8008
	callnative Saga_FinishResonance
	goto Saga_EventScript_Close

@ ---------------------------------------------------------------- text
Saga_Text_Diary1:
	.string "MEW floats up to a bookshelf and\n"
	.string "blows on it. A page unburns itself.$"
Saga_Text_Diary2:
	.string "“SEPT. 2. We asked it for a child\n"
	.string "stronger than any other.\p"
	.string "“It gave us an eyelash, and looked at\n"
	.string "us as if it was sorry for us.\p"
	.string "“If MEWTWO ever reads this: you were\n"
	.string "not made. You were given.”\p"
	.string "Something golden was tucked between\n"
	.string "the pages.$"
Saga_Text_NewInfluence:
	.string "The ANCHOR COMPASS turns on its own.\n"
	.string "It has found a new north: {STR_VAR_1}!$"
Saga_Text_InfluenceDescription:
Saga_Text_InfluenceEntry:
	.string "{STR_VAR_1}: {STR_VAR_2}\p"
	.string "{STR_VAR_3}$"
Saga_Text_InfluenceSleeping:
	.string "{STR_VAR_1}: {STR_VAR_2}\p"
	.string "{STR_VAR_3}\p"
	.string "But its power still sleeps. Perhaps\n"
	.string "its homeland will wake it.$"
Saga_Text_CompassTrembles:
	.string "The ANCHOR COMPASS trembles!\n"
	.string "Something here answers your legends.$"
Saga_Text_CompassMenu:
	.string "ANCHOR COMPASS\n"
	.string "Legends found: {STR_VAR_1} of {STR_VAR_2}$"
Saga_Text_OptListen:
	.string "Listen here$"
Saga_Text_OptPowers:
	.string "Powers$"
Saga_Text_OptArchive:
	.string "Archive$"
Saga_Text_OptChallenge:
	.string "Challenge$"
Saga_Text_ChallengeAsk:
	.string "How rough should the road be?\n"
	.string "It changes the level of TRAINERS.$"
Saga_Text_Easy:
	.string "Gentle$"
Saga_Text_Normal:
	.string "Balanced$"
Saga_Text_Hard:
	.string "Rough$"
Saga_Text_ChallengeSet:
	.string "The needle settles. You can change\n"
	.string "your mind at any time.$"
Saga_Text_OptExit:
	.string "Exit$"
Saga_Text_NothingHere:
	.string "You listen closely…\n"
	.string "The needle does not move.$"
Saga_Text_LegendLeft:
	.string "It vanished, but the needle still\n"
	.string "points here. It will come back.$"
Saga_Text_NoPowers:
	.string "No legend traveling with you has a\n"
	.string "power to call upon.$"
Saga_Text_ArchiveRegion:
	.string "Which region?$"
Saga_Text_Kanto:
	.string "KANTO$"
Saga_Text_Johto:
	.string "JOHTO$"
Saga_Text_Hoenn:
	.string "HOENN$"
Saga_Text_Sinnoh:
	.string "SINNOH$"
Saga_Text_Unova:
	.string "UNOVA$"
Saga_Text_Kalos:
	.string "KALOS$"
Saga_Text_Alola:
	.string "ALOLA$"
Saga_Text_Galar:
	.string "GALAR$"
Saga_Text_Paldea:
	.string "PALDEA$"
Saga_Text_EntryUnknown:
	.string "The page is blank. Only a legend can\n"
	.string "write on it.$"
Saga_Text_EntrySeen:
	.string "{STR_VAR_1} has been seen, but it does\n"
	.string "not trust you with its power yet.$"
Saga_Text_PulseFound:
	.string "The pulse bounces back!\n"
	.string "Hidden items around here: {STR_VAR_1}\p"
	.string "The nearest is about {STR_VAR_3} steps\n"
	.string "away, to the {STR_VAR_2}.$"
Saga_Text_PulseNothing:
	.string "The pulse fades away.\n"
	.string "Nothing is hidden here.$"
Saga_Text_BarrierUp:
	.string "MEWTWO raised a psychic barrier!\n"
	.string "No wild POKéMON will come near.$"
Saga_Text_BarrierDown:
	.string "MEWTWO lowered the barrier.$"
Saga_Text_TrailFound:
	.string "Thunder rolls far away…\n"
	.string "{STR_VAR_1} is near {STR_VAR_2}!$"
Saga_Text_TrailNothing:
	.string "RAIKOU listens to the clouds, but\n"
	.string "nobody is running tonight.$"
Saga_Text_Roar:
	.string "The roar wakes everything around!\n"
	.string "Strong wild POKéMON are drawn in!$"
Saga_Text_BreathOfTime:
	.string "A day goes by for every berry you\n"
	.string "planted, all in one breath.$"
Saga_Text_Resting:
	.string "It already used its power today.\n"
	.string "Let it rest until tomorrow.$"
Saga_Text_NotHere:
	.string "There is no open sky here.$"
Saga_Text_Deluge:
	.string "The clouds obey KYOGRE!$"
Saga_Text_ScorchedLand:
	.string "The sunlight obeys GROUDON!$"
Saga_Text_ClearSkies:
	.string "RAYQUAZA tears the clouds apart!$"
Saga_Text_Anomaly:
	.string "The grass around you flickers.\n"
	.string "Something rare has changed places…$"
Saga_Text_WishAsk:
	.string "JIRACHI opens its third eye.\n"
	.string "What do you wish for?$"
Saga_Text_WishHealth:
	.string "Health$"
Saga_Text_WishFortune:
	.string "Fortune$"
Saga_Text_WishGift:
	.string "A gift$"
Saga_Text_WishHealthDone:
	.string "Your team feels better than ever!$"
Saga_Text_WishFortuneDone:
	.string "¥{STR_VAR_1} fell from the sky!$"
Saga_Text_Past1:
	.string "CELEBI touches the burnt wall.\n"
	.string "The soot begins to fall upward…$"
Saga_Text_Past2:
	.string "The mansion is whole. It smells of\n"
	.string "varnish and coffee.\p"
	.string "MAN: Oh! A visitor? Forgive the mess.\n"
	.string "I am FUJI. We came back from GUYANA\l"
	.string "with… well, with a friend.\p"
	.string "He holds a single eyelash inside a\n"
	.string "glass tube, as if it were alive.$"
Saga_Text_PastQuestion:
	.string "FUJI: Tell me honestly. If you could\n"
	.string "make life from this… would you?$"
Saga_Text_PastTell:
	.string "Tell him the future$"
Saga_Text_PastSilent:
	.string "Stay silent$"
Saga_Text_PastTold:
	.string "You tell him about the fire, and of\n"
	.string "the one who woke up alone.\p"
	.string "FUJI: …Then, if I am too weak to\n"
	.string "stop, let me at least be sorry.\p"
	.string "One day I will take care of every\n"
	.string "POKéMON nobody wants.$"
Saga_Text_PastKept:
	.string "FUJI studies your face.\p"
	.string "FUJI: I see. So it does happen, and\n"
	.string "you came all this way not to say it.$"
Saga_Text_PastReturn:
	.string "Soot. Silence. Broken glass.\p"
	.string "Something is in your hand: a tube\n"
	.string "with a label in FUJI's writing.\l"
	.string "“For whoever forgives me.”$"

	.align 2
