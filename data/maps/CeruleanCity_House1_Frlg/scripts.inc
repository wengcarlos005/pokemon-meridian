CeruleanCity_House1_Frlg_MapScripts::
	.byte 0

CeruleanCity_House1_EventScript_BadgeGuy::
	lock
	faceplayer
	msgbox CeruleanCity_House1_Text_BadgesHaveAmazingSecrets
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeAnotherBadge::
	message CeruleanCity_House1_Text_DescribeWhichBadge
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BADGES
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, CeruleanCity_House1_EventScript_DescribeBoulderBadge
	case 1, CeruleanCity_House1_EventScript_DescribeCascadeBadge
	case 2, CeruleanCity_House1_EventScript_DescribeThunderBadge
	case 3, CeruleanCity_House1_EventScript_DescribeRainbowBadge
	case 4, CeruleanCity_House1_EventScript_DescribeSoulBadge
	case 5, CeruleanCity_House1_EventScript_DescribeMarshBadge
	case 6, CeruleanCity_House1_EventScript_DescribeVolcanoBadge
	case 7, CeruleanCity_House1_EventScript_DescribeEarthBadge
	case 8, CeruleanCity_House1_EventScript_StopDescribingBadges
	case 127, CeruleanCity_House1_EventScript_StopDescribingBadges
	end

CeruleanCity_House1_EventScript_DescribeBoulderBadge::
	msgbox CeruleanCity_House1_Text_AttackStatFlash
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeCascadeBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv30Cut
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeThunderBadge::
	msgbox CeruleanCity_House1_Text_SpeedStatFly
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeRainbowBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv50Strength
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeSoulBadge::
	msgbox CeruleanCity_House1_Text_DefenseStatSurf
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeMarshBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv70RockSmash
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeVolcanoBadge::
	msgbox CeruleanCity_House1_Text_SpStatsWaterfall
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeEarthBadge::
	msgbox CeruleanCity_House1_Text_AllMonsWillObeyYou
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_StopDescribingBadges::
	msgbox CeruleanCity_House1_Text_ComeVisitAnytime
	release
	end

CeruleanCity_House1_Text_BadgesHaveAmazingSecrets::
	.string "Só TREINADORES habilidosos conseguem\n"
	.string "reunir INSÍGNIAS POKéMON.\p"
	.string "Vejo que você tem pelo menos uma.\p"
	.string "Sabia que elas guardam segredos\n"
	.string "incríveis?$"

CeruleanCity_House1_Text_DescribeWhichBadge::
	.string "Muito bem…\p"
	.string "Qual das oito INSÍGNIAS devo explicar?$"

CeruleanCity_House1_Text_ComeVisitAnytime::
	.string "Venha me visitar quando quiser.$"

CeruleanCity_House1_Text_AttackStatFlash::
	.string "O ATAQUE de todos os seus POKéMON\n"
	.string "aumenta um pouco.\p"
	.string "Ela também permite usar FLASH fora da\n"
	.string "batalha.$"

CeruleanCity_House1_Text_ObeyLv30Cut::
	.string "Os POKéMON até o nível 30 vão obedecer.\p"
	.string "Até os forasteiros, que vieram de\n"
	.string "trocas.\p"
	.string "Mas os de nível maior vão ser rebeldes\n"
	.string "na batalha.\p"
	.string "Ela também permite usar CUT fora da\n"
	.string "batalha.$"

CeruleanCity_House1_Text_SpeedStatFly::
	.string "A VELOCIDADE de todos os seus POKéMON\n"
	.string "aumenta um pouco.\p"
	.string "Ela também permite usar FLY fora da\n"
	.string "batalha.$"

CeruleanCity_House1_Text_ObeyLv50Strength::
	.string "Os POKéMON até o nível 50 vão obedecer.\p"
	.string "Até os forasteiros, que vieram de\n"
	.string "trocas.\p"
	.string "Mas os de nível maior vão ser rebeldes\n"
	.string "na batalha.\p"
	.string "Ela também permite usar STRENGTH fora\n"
	.string "da batalha.$"

CeruleanCity_House1_Text_DefenseStatSurf::
	.string "A DEFESA de todos os seus POKéMON\n"
	.string "aumenta um pouco.\p"
	.string "Ela também permite usar SURF fora da\n"
	.string "batalha.$"

CeruleanCity_House1_Text_ObeyLv70RockSmash::
	.string "Os POKéMON até o nível 70 vão obedecer.\p"
	.string "Até os forasteiros, que vieram de\n"
	.string "trocas.\p"
	.string "Mas os de nível maior vão ser rebeldes\n"
	.string "na batalha.\p"
	.string "Ela também permite usar ROCK SMASH\n"
	.string "fora da batalha.$"

CeruleanCity_House1_Text_SpStatsWaterfall::
	.string "O ATQ. ESP. e a DEF. ESP. de todos os\n"
	.string "seus POKéMON aumentam um pouco.\p"
	.string "Ela também permite usar WATERFALL fora\n"
	.string "da batalha.$"

CeruleanCity_House1_Text_AllMonsWillObeyYou::
	.string "Todos os POKéMON vão obedecer a você!$"

