Route12_FishingHouse_Frlg_MapScripts::
	.byte 0

Route12_FishingHouse_EventScript_FishingGuruBrother::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SUPER_ROD, Route12_FishingHouse_EventScript_CheckMagikarpRecord
	msgbox Route12_FishingHouse_Text_DoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route12_FishingHouse_EventScript_GiveSuperRod
	msgbox Route12_FishingHouse_Text_OhThatsDisappointing
	release
	end

Route12_FishingHouse_EventScript_GiveSuperRod::
	checkitemspace ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoRoomForSuperRod
	additem ITEM_SUPER_ROD
	msgbox Route12_FishingHouse_Text_TakeThisAndFish
	msgreceiveditem Route12_FishingHouse_Text_ReceivedSuperRod, ITEM_SUPER_ROD
	setflag FLAG_GOT_SUPER_ROD
	msgbox Route12_FishingHouse_Text_IfYouCatchBigMagikarpShowMe
	release
	end

Route12_FishingHouse_EventScript_NoRoomForSuperRod::
	msgbox Route12_FishingHouse_Text_NoRoomForGift
	release
	end

Route12_FishingHouse_EventScript_CheckMagikarpRecord::
	setvar VAR_0x8004, SPECIES_MAGIKARP
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoMagikarpInParty
	special GetMagikarpSizeRecordInfo
	msgbox Route12_FishingHouse_Text_OhMagikarpAllowMeToSee
	special ChoosePartyMon
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_ge VAR_RESULT, PARTY_SIZE, Route12_FishingHouse_EventScript_CancelShowMon
	special CompareMagikarpSize
	goto_if_eq VAR_RESULT, 1, Route12_FishingHouse_EventScript_NotMagikarp
	goto_if_eq VAR_RESULT, 2, Route12_FishingHouse_EventScript_NotRecordMagikarp
	goto_if_eq VAR_RESULT, 3, Route12_FishingHouse_EventScript_NewRecordMagikarp
	goto_if_eq VAR_RESULT, 4, Route12_FishingHouse_EventScript_TieRecordMagikarp
	release
	end

Route12_FishingHouse_EventScript_NoMagikarpInParty::
	msgbox Route12_FishingHouse_Text_TryFishingBringMeMagikarp
	release
	end

Route12_FishingHouse_EventScript_CancelShowMon::
	release
	end

Route12_FishingHouse_EventScript_NotMagikarp::
	msgbox Route12_FishingHouse_Text_DoesntLookLikeMagikarp
	release
	end

Route12_FishingHouse_EventScript_NotRecordMagikarp::
	goto_if_unset FLAG_GOT_RECORD_SETTING_MAGIKARP, Route12_FishingHouse_EventScript_NewRecordMagikarp
	msgbox Route12_FishingHouse_Text_HmmXSizeDoesntMeasureUp
	release
	end

Route12_FishingHouse_EventScript_TieRecordMagikarp::
	goto_if_unset FLAG_GOT_RECORD_SETTING_MAGIKARP, Route12_FishingHouse_EventScript_NewRecordMagikarp
	msgbox Route12_FishingHouse_Text_HuhXSizeSameSizeAsLast
	release
	end

Route12_FishingHouse_EventScript_NewRecordMagikarp::
	setflag FLAG_GOT_RECORD_SETTING_MAGIKARP
	msgbox Route12_FishingHouse_Text_WhoaXSizeTakeThis
	giveitem ITEM_NET_BALL
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoRoomForNetBall
	msgbox Route12_FishingHouse_Text_LookForwardToGreaterRecords
	release
	end

Route12_FishingHouse_EventScript_NoRoomForNetBall::
	msgbox Route12_FishingHouse_Text_NoRoomForGift
	release
	end

Route12_FishingHouse_EventScript_MagikarpRecordSign::
	lockall
	goto_if_set FLAG_GOT_RECORD_SETTING_MAGIKARP, Route12_FishingHouse_EventScript_MagikarpRecordSignRecordSet
	msgbox Route12_FishingHouse_Text_BlankChartOfSomeSort
	releaseall
	end

Route12_FishingHouse_EventScript_MagikarpRecordSignRecordSet::
	special GetMagikarpSizeRecordInfo
	msgbox Route12_FishingHouse_Text_MostGiganticMagikarpXSize
	releaseall
	end

Route12_FishingHouse_Text_DoYouLikeToFish::
	.string "Sou o irmão mais novo do GURU DA PESCA.\p"
	.string "Eu simplesmente aaamo pescar! Não vivo\n"
	.string "sem isso.\p"
	.string "Me diga, você gosta de pescar?$"

Route12_FishingHouse_Text_TakeThisAndFish::
	.string "Ótimo! Gostei do seu estilo. Acho que\n"
	.string "podemos ser amigos.\p"
	.string "Tome isto e vá pescar!$"

Route12_FishingHouse_Text_ReceivedSuperRod::
	.string "{PLAYER} recebeu uma SUPER ROD do irmão\n"
	.string "do GURU DA PESCA.$"

Route12_FishingHouse_Text_IfYouCatchBigMagikarpShowMe::
	.string "Pescar é um modo de vida! É como a mais\n"
	.string "fina poesia.\p"
	.string "Dos mares aos rios, vá e fisgue o maior\n"
	.string "de todos.\p"
	.string "Agora, um pedido.\p"
	.string "Se pegar um MAGIKARP grande com essa\n"
	.string "VARA, quero ver.\p"
	.string "Tanto quanto pescar, adoro ver\n"
	.string "MAGIKARP gigantescos.$"

Route12_FishingHouse_Text_OhThatsDisappointing::
	.string "Ah… Que decepção…$"

Route12_FishingHouse_Text_TryFishingBringMeMagikarp::
	.string "Olá, {PLAYER}! Tem pescado?\p"
	.string "Experimente a SUPER ROD em qualquer\n"
	.string "lugar com água.\p"
	.string "Em cada lugar há POKéMON diferentes.\p"
	.string "Ah, e não se esqueça de me trazer um\n"
	.string "MAGIKARP gigante.$"

Route12_FishingHouse_Text_OhMagikarpAllowMeToSee::
	.string "Hein? {PLAYER}? Ora, se não é um\n"
	.string "MAGIKARP!\p"
	.string "Deixe eu ver, rápido!$"

Route12_FishingHouse_Text_WhoaXSizeTakeThis::
	.string "… … …Uou! {STR_VAR_2}!\p"
	.string "Você entende como poucos a poesia da\n"
	.string "pesca!\p"
	.string "Tome isto. Eu insisto!$"

Route12_FishingHouse_Text_LookForwardToGreaterRecords::
	.string "Espero ver recordes ainda maiores!$"

Route12_FishingHouse_Text_HuhXSizeSameSizeAsLast::
	.string "Hein? {STR_VAR_2}?\p"
	.string "É do mesmo tamanho do que vi antes.$"

Route12_FishingHouse_Text_HmmXSizeDoesntMeasureUp::
	.string "Hmm… Este tem {STR_VAR_2}.\p"
	.string "Não chega aos {STR_VAR_3} do que você\n"
	.string "trouxe antes.$"

Route12_FishingHouse_Text_DoesntLookLikeMagikarp::
	.string "Hã… Isso não parece um MAGIKARP.$"

Route12_FishingHouse_Text_NoRoomForGift::
	.string "Ah, não!\p"
	.string "Eu tinha um presente para você, mas\n"
	.string "falta espaço.$"

Route12_FishingHouse_Text_MostGiganticMagikarpXSize::
	.string "O MAGIKARP mais gigante que já vi…\p"
	.string "{STR_VAR_3}!$"

Route12_FishingHouse_Text_BlankChartOfSomeSort::
	.string "É uma tabela em branco.\p"
	.string "Há espaços para anotar algum tipo de\n"
	.string "recorde.$"
