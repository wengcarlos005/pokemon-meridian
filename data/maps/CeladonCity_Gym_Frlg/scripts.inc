CeladonCity_Gym_Frlg_MapScripts::
	.byte 0

CeladonCity_Gym_EventScript_Erika::
	famechecker FAMECHECKER_ERIKA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_ERIKA, CeladonCity_Gym_Text_ErikaIntro, CeladonCity_Gym_Text_ErikaDefeat, CeladonCity_Gym_EventScript_DefeatedErika, NO_MUSIC
	goto_if_unset FLAG_GOT_TM19_FROM_ERIKA, CeladonCity_Gym_EventScript_GiveTM19
	famechecker FAMECHECKER_ERIKA, 4
	msgbox CeladonCity_Gym_Text_ErikaPostBattle
	release
	end

CeladonCity_Gym_EventScript_DefeatedErika::
	famechecker FAMECHECKER_ERIKA, 1
	clearflag FLAG_HIDE_FAME_CHECKER_ERIKA_JOURNALS
	setflag FLAG_DEFEATED_ERIKA
	setflag FLAG_BADGE04_GET
	set_gym_trainers_frlg 4
	goto CeladonCity_Gym_EventScript_GiveTM19
	end

CeladonCity_Gym_EventScript_GiveTM19::
	msgbox CeladonCity_Gym_Text_ExplainRainbowBadgeTakeThis
	checkitemspace ITEM_TM19
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Gym_EventScript_NoRoomForTM19
	giveitem_msg CeladonCity_Gym_Text_ReceivedTM19FromErika, ITEM_TM19
	setflag FLAG_GOT_TM19_FROM_ERIKA
	msgbox CeladonCity_Gym_Text_ExplainTM19
	release
	end

CeladonCity_Gym_EventScript_NoRoomForTM19::
	msgbox CeladonCity_Gym_Text_ShouldMakeRoomForThis
	release
	end

CeladonCity_Gym_EventScript_Kay::
	trainerbattle_single TRAINER_LASS_KAY, CeladonCity_Gym_Text_KayIntro, CeladonCity_Gym_Text_KayDefeat
	msgbox CeladonCity_Gym_Text_KayPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Lisa::
	trainerbattle_single TRAINER_LASS_LISA, CeladonCity_Gym_Text_LisaIntro, CeladonCity_Gym_Text_LisaDefeat
	famechecker FAMECHECKER_ERIKA, 2
	msgbox CeladonCity_Gym_Text_LisaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Tina::
	trainerbattle_single TRAINER_PICNICKER_TINA, CeladonCity_Gym_Text_TinaIntro, CeladonCity_Gym_Text_TinaDefeat
	msgbox CeladonCity_Gym_Text_TinaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Bridget::
	trainerbattle_single TRAINER_BEAUTY_BRIDGET, CeladonCity_Gym_Text_BridgetIntro, CeladonCity_Gym_Text_BridgetDefeat
	msgbox CeladonCity_Gym_Text_BridgetPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Tamia::
	trainerbattle_single TRAINER_BEAUTY_TAMIA, CeladonCity_Gym_Text_TamiaIntro, CeladonCity_Gym_Text_TamiaDefeat
	famechecker FAMECHECKER_ERIKA, 3
	msgbox CeladonCity_Gym_Text_TamiaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Lori::
	trainerbattle_single TRAINER_BEAUTY_LORI, CeladonCity_Gym_Text_LoriIntro, CeladonCity_Gym_Text_LoriDefeat
	msgbox CeladonCity_Gym_Text_LoriPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Mary::
	trainerbattle_single TRAINER_COOLTRAINER_MARY, CeladonCity_Gym_Text_MaryIntro, CeladonCity_Gym_Text_MaryDefeat
	msgbox CeladonCity_Gym_Text_MaryPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, CeladonCity_Gym_EventScript_GymStatuePostVictory
	msgbox CeladonCity_Gym_Text_GymStatue
	releaseall
	end

CeladonCity_Gym_EventScript_GymStatuePostVictory::
	msgbox CeladonCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

CeladonCity_Gym_Text_ErikaIntro::
	.string "Olá… Que tempo gostoso, não é? Tão\n"
	.string "agradável…\p"
	.string "…Ai, ai… Acho que cochilei. Boas-vindas.\p"
	.string "Meu nome é ERIKA. Sou a LÍDER do\n"
	.string "GINÁSIO de CELADON.\p"
	.string "Estudo a arte dos arranjos de flores.\p"
	.string "Meus POKéMON são todos do tipo PLANTA.\p"
	.string "…Ah, perdão, eu não sabia que você\n"
	.string "queria me desafiar.\p"
	.string "Muito bem, mas eu não vou perder.{PLAY_BGM MUS_RG_ENCOUNTER_GYM_LEADER}$"

CeladonCity_Gym_Text_ErikaDefeat::
	.string "Oh! Eu admito a derrota. Sua força é\n"
	.string "notável.\p"
	.string "Devo lhe conceder a RAINBOWBADGE.$"

CeladonCity_Gym_Text_ErikaPostBattle::
	.string "Você está catalogando POKéMON?\n"
	.string "Confesso que me impressiona.\p"
	.string "Eu jamais colecionaria POKéMON que não\n"
	.string "fossem bonitos.$"

CeladonCity_Gym_Text_ExplainRainbowBadgeTakeThis::
	.string "Com a RAINBOWBADGE, POKéMON até o\n"
	.string "nível 50 obedecem.\p"
	.string "Ela também permite usar STRENGTH\n"
	.string "dentro e fora de batalha.\p"
	.string "Leve isto também, por favor.$"

CeladonCity_Gym_Text_ReceivedTM19FromErika::
	.string "{PLAYER} recebeu o TM19 de ERIKA.$"

CeladonCity_Gym_Text_ExplainTM19::
	.string "O TM19 contém GIGA DRAIN.\p"
	.string "Metade do dano causado vira cura para o\n"
	.string "seu POKéMON.\p"
	.string "Não é um golpe maravilhoso?$"

CeladonCity_Gym_Text_ShouldMakeRoomForThis::
	.string "É melhor abrir espaço para isto.$"

CeladonCity_Gym_Text_KayIntro::
	.string "Vou contar uma coisa sobre este\n"
	.string "GINÁSIO.\p"
	.string "Só damas de verdade podem entrar!$"

CeladonCity_Gym_Text_KayDefeat::
	.string "Que falta de delicadeza!$"

CeladonCity_Gym_Text_KayPostBattle::
	.string "Blé! Tomara que a ERIKA acabe com você!$"

CeladonCity_Gym_Text_BridgetIntro::
	.string "Ah, boas-vindas. Eu já estava com tédio.$"

CeladonCity_Gym_Text_BridgetDefeat::
	.string "Minha maquiagem!$"

CeladonCity_Gym_Text_BridgetPostBattle::
	.string "POKéMON do tipo PLANTA são fortes\n"
	.string "contra o tipo ÁGUA.\p"
	.string "Também levam vantagem sobre os tipos\n"
	.string "PEDRA e TERRA.$"

CeladonCity_Gym_Text_TinaIntro::
	.string "…Não era você espiando aqui dentro\n"
	.string "agora há pouco?$"

CeladonCity_Gym_Text_TinaDefeat::
	.string "Você me abriu os olhos!$"

CeladonCity_Gym_Text_TinaPostBattle::
	.string "Ah, você estava olhando a ERIKA… Não\n"
	.string "era para mim…$"

CeladonCity_Gym_Text_TamiaIntro::
	.string "Olha, olha! Veja o meu POKéMON!\p"
	.string "Eu gosto do tipo PLANTA porque é fácil\n"
	.string "de criar.$"

CeladonCity_Gym_Text_TamiaDefeat::
	.string "Não!$"

CeladonCity_Gym_Text_TamiaPostBattle::
	.string "Só usamos POKéMON do tipo PLANTA no\n"
	.string "nosso GINÁSIO.\p"
	.string "Por quê? Também usamos nos arranjos de\n"
	.string "flores!$"

CeladonCity_Gym_Text_LisaIntro::
	.string "Ei, você!\p"
	.string "Não gostamos de POKéMON dos tipos\n"
	.string "INSETO ou FOGO aqui!$"

CeladonCity_Gym_Text_LisaDefeat::
	.string "Oh! Ora, ora!$"

CeladonCity_Gym_Text_LisaPostBattle::
	.string "Nossa LÍDER ERIKA é quietinha, mas é\n"
	.string "famosa por aqui.$"

CeladonCity_Gym_Text_LoriIntro::
	.string "Muito prazer. Meu passatempo é treinar\n"
	.string "POKéMON.$"

CeladonCity_Gym_Text_LoriDefeat::
	.string "Oh! Esplêndido!$"

CeladonCity_Gym_Text_LoriPostBattle::
	.string "Vou ter um encontro às cegas. Preciso\n"
	.string "aprender a ser educada, ainda mais se\l"
	.string "tiver que batalhar.$"

CeladonCity_Gym_Text_MaryIntro::
	.string "Boas-vindas ao GINÁSIO de CELADON!\p"
	.string "É melhor não subestimar as moças gentis\n"
	.string "daqui.$"

CeladonCity_Gym_Text_MaryDefeat::
	.string "Ah! Perdi!$"

CeladonCity_Gym_Text_MaryPostBattle::
	.string "Não trouxe meu melhor POKéMON. Espere\n"
	.string "só a próxima vez!$"

CeladonCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE CELADON LÍDER:\n"
	.string "ERIKA\p"
	.string "TREINADORES VENCEDORES: {RIVAL}$"

CeladonCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE CELADON LÍDER:\n"
	.string "ERIKA\p"
	.string "TREINADORES VENCEDORES: {RIVAL},\n"
	.string "{PLAYER}$"

