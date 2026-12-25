AquaHideout_1F_MapScripts::
	.byte 0

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "O quê? O que você quer com a EQUIPE\n"
	.string "AQUA?\p"
	.string "Nosso CHEFE não está! Foi pegar uma\n"
	.string "coisa importante!\p"
	.string "… … Aonde ele foi?\p"
	.string "Wahaha! Acha mesmo que eu contaria\n"
	.string "algo tão crucial?$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	.string "O quê? Você é um recruta da EQUIPE\n"
	.string "MAGMA?\p"
	.string "Dizem que a EQUIPE MAGMA quer\n"
	.string "despertar um POKéMON incrível no\l"
	.string "ESCONDERIJO dela.\p"
	.string "Mas onde será que fica?$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "O quê? O que você quer com a EQUIPE\n"
	.string "AQUA?\p"
	.string "Nosso CHEFE não está! Foi roubar um\n"
	.string "submarino!\p"
	.string "… … Aonde ele foi?\p"
	.string "Wahaha! Acha mesmo que eu contaria\n"
	.string "algo tão crucial?$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "O quê? O que você quer com a EQUIPE\n"
	.string "AQUA?\p"
	.string "Nosso CHEFE não está! Foi para o MT.\n"
	.string "PYRE, na ROTA 122!\p"
	.string "… … Por que ele foi?\p"
	.string "Wahaha! Acha mesmo que eu contaria\n"
	.string "algo tão crucial?$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	.string "O quê? Você é um recruta da EQUIPE\n"
	.string "MAGMA?\p"
	.string "Dizem que a EQUIPE MAGMA está atrás de\n"
	.string "um POKéMON incrível no MT. CHIMNEY.\p"
	.string "Mas como será esse POKéMON?$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "O quê? O que você quer com a EQUIPE\n"
	.string "AQUA?\p"
	.string "Nosso CHEFE não está! Foi para\n"
	.string "SLATEPORT CITY!\p"
	.string "… … Por que ele foi?\p"
	.string "Wahaha! Acha mesmo que eu contaria\n"
	.string "algo tão crucial?$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "Aiaiai! Figura suspeita à vista!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "Grrrrr… Perdi!$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "Levei a derrota pela EQUIPE, mas cumpri\n"
	.string "meu dever…$"

