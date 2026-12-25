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
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_OptListen, Saga_Text_OptPowers, Saga_Text_OptArchive, Saga_Text_OptChallenge, Saga_Text_OptBattles, Saga_Text_OptExit
	switch VAR_RESULT
	case 0, Saga_EventScript_Listen
	case 1, Saga_EventScript_Powers
	case 2, Saga_EventScript_Archive
	case 3, Saga_EventScript_Challenge
	case 4, Saga_EventScript_BattleStyle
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
	dynmultipush Saga_Text_Hisui, REGION_HISUI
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
	.string "MEW flutua até uma estante e sopra. Uma\n"
	.string "página se desqueima sozinha.$"
Saga_Text_Diary2:
	.string "“2 DE SETEMBRO. Pedimos a ele um filho\n"
	.string "mais forte que qualquer outro.\p"
	.string "“Ele nos deu um cílio e nos olhou como\n"
	.string "se tivesse pena de nós.\p"
	.string "“Se MEWTWO um dia ler isto: você não foi\n"
	.string "fabricado. Você foi um presente.”\p"
	.string "Havia algo dourado entre as páginas.$"
Saga_Text_NewInfluence:
	.string "A BÚSSOLA ÂNCORA gira sozinha. Ela\n"
	.string "achou um novo norte: {STR_VAR_1}!$"
Saga_Text_InfluenceDescription:
Saga_Text_InfluenceEntry:
	.string "{STR_VAR_1}: {STR_VAR_2}\p"
	.string "{STR_VAR_3}$"
Saga_Text_InfluenceSleeping:
	.string "{STR_VAR_1}: {STR_VAR_2}\p"
	.string "{STR_VAR_3}\p"
	.string "Mas o poder dele ainda dorme. Talvez a\n"
	.string "terra natal o acorde.$"
Saga_Text_CompassTrembles:
	.string "A BÚSSOLA ÂNCORA treme! Algo aqui\n"
	.string "responde às suas lendas.$"
Saga_Text_CompassMenu:
	.string "BÚSSOLA ÂNCORA Lendas encontradas:\n"
	.string "{STR_VAR_1} de {STR_VAR_2}$"
Saga_Text_OptListen:
	.string "Escutar$"
Saga_Text_OptPowers:
	.string "Poderes$"
Saga_Text_OptArchive:
	.string "Arquivo$"
Saga_Text_OptChallenge:
	.string "Desafio$"
Saga_Text_ChallengeAsk:
	.string "Quão dura deve ser a estrada? Isso\n"
	.string "muda o nível dos TREINADORES.$"
Saga_Text_Easy:
	.string "Suave$"
Saga_Text_Normal:
	.string "Equilibrada$"
Saga_Text_Hard:
	.string "Dura$"
Saga_Text_ChallengeSet:
	.string "A agulha se acalma. Você pode mudar de\n"
	.string "ideia quando quiser.$"
Saga_Text_OptExit:
	.string "Sair$"
Saga_Text_NothingHere:
	.string "Você escuta com atenção… A agulha não\n"
	.string "se move.$"
Saga_Text_LegendLeft:
	.string "Ele sumiu, mas a agulha ainda aponta\n"
	.string "para cá. Ele vai voltar.$"
Saga_Text_NoPowers:
	.string "Nenhuma lenda que viaja com você tem um\n"
	.string "poder para usar agora.$"
Saga_Text_ArchiveRegion:
	.string "Qual região?$"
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

Saga_Text_Hisui::
	.string "HISUI$"
Saga_Text_EntryUnknown:
	.string "A página está em branco. Só uma lenda\n"
	.string "pode escrever nela.$"
Saga_Text_EntrySeen:
	.string "{STR_VAR_1} já foi visto, mas ainda não\n"
	.string "confia o seu poder a você.$"
Saga_Text_PulseFound:
	.string "O pulso volta! Itens escondidos por\n"
	.string "aqui: {STR_VAR_1}\p"
	.string "O mais próximo está a uns {STR_VAR_3}\n"
	.string "passos, na direção {STR_VAR_2}.$"
Saga_Text_PulseNothing:
	.string "O pulso se perde. Não há nada escondido\n"
	.string "aqui.$"
Saga_Text_BarrierUp:
	.string "MEWTWO ergueu uma barreira psíquica!\n"
	.string "Nenhum POKéMON selvagem vai chegar\l"
	.string "perto.$"
Saga_Text_BarrierDown:
	.string "MEWTWO baixou a barreira.$"
Saga_Text_TrailFound:
	.string "Um trovão ecoa ao longe… {STR_VAR_1}\n"
	.string "está perto de {STR_VAR_2}!$"
Saga_Text_TrailNothing:
	.string "RAIKOU escuta as nuvens, mas ninguém\n"
	.string "corre esta noite.$"
Saga_Text_Roar:
	.string "O rugido acorda tudo ao redor! POKéMON\n"
	.string "selvagens fortes se aproximam!$"
Saga_Text_BreathOfTime:
	.string "Um dia passa para cada berry que você\n"
	.string "plantou, tudo num só fôlego.$"
Saga_Text_Resting:
	.string "Ele já usou o poder hoje. Deixe-o\n"
	.string "descansar até amanhã.$"
Saga_Text_NotHere:
	.string "Não há céu aberto aqui.$"
Saga_Text_Deluge:
	.string "As nuvens obedecem a KYOGRE!$"
Saga_Text_ScorchedLand:
	.string "O sol obedece a GROUDON!$"
Saga_Text_ClearSkies:
	.string "RAYQUAZA rasga as nuvens!$"
Saga_Text_Anomaly:
	.string "A grama ao redor tremula. Algo raro\n"
	.string "trocou de lugar…$"
Saga_Text_WishAsk:
	.string "JIRACHI abre o terceiro olho. O que\n"
	.string "você deseja?$"
Saga_Text_WishHealth:
	.string "Saúde$"
Saga_Text_WishFortune:
	.string "Fortuna$"
Saga_Text_WishGift:
	.string "Um presente$"
Saga_Text_WishHealthDone:
	.string "Sua equipe nunca se sentiu tão bem!$"
Saga_Text_WishFortuneDone:
	.string "¥{STR_VAR_1} caíram do céu!$"
Saga_Text_Past1:
	.string "CELEBI toca a parede queimada. A\n"
	.string "fuligem começa a cair para cima…$"
Saga_Text_Past2:
	.string "A mansão está inteira. Cheira a verniz e\n"
	.string "café.\p"
	.string "HOMEM: Ah! Uma visita? Perdoe a\n"
	.string "bagunça. Eu sou FUJI. Voltamos da\l"
	.string "GUIANA com… bem, com um amigo.\p"
	.string "Ele segura um único cílio num tubo de\n"
	.string "vidro, como se estivesse vivo.$"
Saga_Text_PastQuestion:
	.string "FUJI: Diga com sinceridade. Se você\n"
	.string "pudesse criar vida a partir disto…\l"
	.string "criaria?$"
Saga_Text_PastTell:
	.string "Contar o futuro$"
Saga_Text_PastSilent:
	.string "Ficar em silêncio$"
Saga_Text_PastTold:
	.string "Você conta do incêndio, e daquele que\n"
	.string "acordou sozinho.\p"
	.string "FUJI: …Então, se sou fraco demais para\n"
	.string "parar, que ao menos eu me arrependa.\p"
	.string "Um dia vou cuidar de todos os POKéMON\n"
	.string "que ninguém quer.$"
Saga_Text_PastKept:
	.string "FUJI estuda o seu rosto.\p"
	.string "FUJI: Entendo. Então acontece mesmo, e\n"
	.string "você veio até aqui para não me dizer.$"
Saga_Text_PastReturn:
	.string "Fuligem. Silêncio. Vidro quebrado.\p"
	.string "Há algo na sua mão: um tubo com a letra\n"
	.string "de FUJI na etiqueta. “Para quem me\l"
	.string "perdoar.”$"

	.align 2
