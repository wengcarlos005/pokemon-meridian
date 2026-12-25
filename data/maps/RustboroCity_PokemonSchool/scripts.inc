RustboroCity_PokemonSchool_MapScripts::
	.byte 0

RustboroCity_PokemonSchool_EventScript_Blackboard::
	lockall
	msgbox RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic::
	message RustboroCity_PokemonSchool_Text_ReadWhichTopic
	waitmessage
	multichoicegrid 8, 1, MULTI_STATUS_INFO, 3, FALSE
	switch VAR_RESULT
	case 0, RustboroCity_PokemonSchool_EventScript_Poison
	case 1, RustboroCity_PokemonSchool_EventScript_Paralysis
	case 2, RustboroCity_PokemonSchool_EventScript_Sleep
	case 3, RustboroCity_PokemonSchool_EventScript_Burn
	case 4, RustboroCity_PokemonSchool_EventScript_Freeze
	case 5, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	case MULTI_B_PRESSED, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	end

RustboroCity_PokemonSchool_EventScript_Poison::
	msgbox RustboroCity_PokemonSchool_Text_ExplainPoison, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Paralysis::
	msgbox RustboroCity_PokemonSchool_Text_ExplainParalysis, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Sleep::
	msgbox RustboroCity_PokemonSchool_Text_ExplainSleep, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Burn::
	msgbox RustboroCity_PokemonSchool_Text_ExplainBurn, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Freeze::
	msgbox RustboroCity_PokemonSchool_Text_ExplainFreeze, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ExitTopicSelect::
	releaseall
	end

RustboroCity_PokemonSchool_EventScript_GameboyKid1::
	msgbox RustboroCity_PokemonSchool_Text_TradingRightNow, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_GameboyKid2::
	msgbox RustboroCity_PokemonSchool_Text_AlwaysWantedSeedot, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_RichBoy::
	msgbox RustboroCity_PokemonSchool_Text_PokemontCantUseManMadeItems, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_Lass::
	msgbox RustboroCity_PokemonSchool_Text_ConfusedPokemonAttacksItself, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_SchoolKidM::
	msgbox RustboroCity_PokemonSchool_Text_PokemonHealItselfWithBerry, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_StudentNotebook::
	msgbox RustboroCity_PokemonSchool_Text_StudentsNotes, MSGBOX_SIGN
	end

RustboroCity_PokemonSchool_EventScript_Teacher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_QUICK_CLAW, RustboroCity_PokemonSchool_EventScript_GaveQuickClaw
	call_if_eq VAR_FACING, DIR_EAST, RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsEast
	call_if_eq VAR_FACING, DIR_WEST, RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsWest
	msgbox RustboroCity_PokemonSchool_Text_StudentsWhoDontStudyGetQuickClaw, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	setflag FLAG_RECEIVED_QUICK_CLAW
	release
	end

RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsEast::
	applymovement VAR_LAST_TALKED, RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsEast
	waitmovement 0
	return

RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsWest::
	applymovement VAR_LAST_TALKED, RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsWest
	waitmovement 0
	return

RustboroCity_PokemonSchool_EventScript_GaveQuickClaw::
	msgbox RustboroCity_PokemonSchool_Text_ExplainQuickClaw, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsWest:
	walk_left
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_right
	delay_16
	delay_16
	delay_8
	walk_up
	walk_left
	walk_left
	walk_up
	walk_up
	walk_right
	step_end

RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsEast:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_left
	walk_left
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_right
	delay_16
	delay_16
	delay_8
	walk_up
	walk_right
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

RustboroCity_PokemonSchool_EventScript_Scott::
	lock
	faceplayer
	goto_if_set FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE, RustboroCity_PokemonSchool_EventScript_ScottWatchStudents
	goto_if_set FLAG_MET_SCOTT_RUSTBORO, RustboroCity_PokemonSchool_EventScript_ScottSpokeAlready
	goto_if_set FLAG_BADGE01_GET, RustboroCity_PokemonSchool_EventScript_ScottGreetHasBadge
	msgbox RustboroCity_PokemonSchool_Text_ScottMetAlreadyCut, MSGBOX_DEFAULT
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_RUSTBORO
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottSpokeAlready::
	goto_if_set FLAG_BADGE01_GET, RustboroCity_PokemonSchool_EventScript_ScottNoticeBadge
	msgbox RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown, MSGBOX_DEFAULT
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottGreetHasBadge::
	msgbox RustboroCity_PokemonSchool_Text_ScottMetAlreadyStoneBadge, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge
	end

RustboroCity_PokemonSchool_EventScript_ScottNoticeBadge::
	msgbox RustboroCity_PokemonSchool_Text_ScottStoneBadge, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge
	end

RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge::
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottWatchStudents::
	msgbox RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown, MSGBOX_DEFAULT
	release
	end

RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges:
	.string "O quadro lista as condições que podem\n"
	.string "afetar os POKéMON em batalha.$"

RustboroCity_PokemonSchool_Text_ReadWhichTopic:
	.string "Qual tópico quer ler?$"

RustboroCity_PokemonSchool_Text_ExplainPoison:
	.string "Um POKéMON envenenado perde HP aos\n"
	.string "poucos.\p"
	.string "O efeito continua depois da batalha.\p"
	.string "O HP dele cai enquanto viaja.\p"
	.string "Cure com um ANTIDOTE.$"

RustboroCity_PokemonSchool_Text_ExplainParalysis:
	.string "Um POKéMON paralisado perde\n"
	.string "VELOCIDADE.\p"
	.string "E às vezes não consegue se mexer na\n"
	.string "batalha.\p"
	.string "A paralisia continua depois. Cure com um\n"
	.string "PARLYZ HEAL.$"

RustboroCity_PokemonSchool_Text_ExplainSleep:
	.string "Um POKéMON dormindo não consegue\n"
	.string "atacar.\p"
	.string "Pode acordar sozinho, mas, se a batalha\n"
	.string "acabar antes, continua dormindo.\p"
	.string "Acorde-o com um AWAKENING.$"

RustboroCity_PokemonSchool_Text_ExplainBurn:
	.string "A queimadura reduz o ATAQUE e tira HP\n"
	.string "aos poucos.\p"
	.string "Ela continua depois da batalha. Cure\n"
	.string "com um BURN HEAL.$"

RustboroCity_PokemonSchool_Text_ExplainFreeze:
	.string "Um POKéMON congelado fica totalmente\n"
	.string "indefeso.\p"
	.string "Continua congelado depois da batalha.\n"
	.string "Descongele com um ICE HEAL.$"

RustboroCity_PokemonSchool_Text_StudentsWhoDontStudyGetQuickClaw:
	.string "Quem não estuda prova um gostinho da\n"
	.string "minha QUICK CLAW.\p"
	.string "O jeito como você usar este item vai\n"
	.string "mostrar se é bom aluno.$"

RustboroCity_PokemonSchool_Text_ExplainQuickClaw:
	.string "Um POKéMON com a QUICK CLAW às vezes\n"
	.string "age antes do adversário.\p"
	.string "Há muitos outros itens para os POKéMON\n"
	.string "segurarem.\p"
	.string "Só isso já dá muita matéria para\n"
	.string "estudar!$"

RustboroCity_PokemonSchool_Text_TradingRightNow:
	.string "Estou trocando POKéMON com meu amigo\n"
	.string "agora.$"

RustboroCity_PokemonSchool_Text_AlwaysWantedSeedot:
	.string "Sempre quis um SEEDOT, e enfim vou ter\n"
	.string "um!$"

RustboroCity_PokemonSchool_Text_PokemontCantUseManMadeItems:
	.string "Os POKéMON podem segurar itens, mas\n"
	.string "não sabem usar os feitos por gente,\l"
	.string "como POTION e ANTIDOTE.$"

RustboroCity_PokemonSchool_Text_ConfusedPokemonAttacksItself:
	.string "Sabe que alguns golpes podem confundir\n"
	.string "um POKéMON?\p"
	.string "Um POKéMON confuso às vezes ataca a si\n"
	.string "mesmo sem querer.\p"
	.string "Mas, ao sair da batalha, volta ao normal.$"

RustboroCity_PokemonSchool_Text_PokemonHealItselfWithBerry:
	.string "Um POKéMON que segura uma FRUTA se\n"
	.string "cura sozinho…\p"
	.string "Há muitos tipos de item que os POKéMON\n"
	.string "podem segurar…\p"
	.string "Puxa, como é difícil anotar tudo…$"

RustboroCity_PokemonSchool_Text_StudentsNotes:
	.string "É o caderno deste aluno…\p"
	.string "POKéMON são capturados com POKé\n"
	.string "BOLAS.\p"
	.string "Um TREINADOR pode levar até seis\n"
	.string "POKéMON.\p"
	.string "TREINADOR é quem captura POKéMON, cria\n"
	.string "e batalha com eles.\p"
	.string "Sua missão é vencer os fortes\n"
	.string "TREINADORES que esperam nos GINÁSIOS\l"
	.string "POKéMON.$"

RustboroCity_PokemonSchool_Text_ScottMetAlreadyCut:
	.string "Olá? Já não nos vimos antes? Acho que\n"
	.string "foi em PETALBURG CITY.\p"
	.string "Deixe eu me apresentar. Meu nome é\n"
	.string "SCOTT.\p"
	.string "Viajo por toda parte em busca de\n"
	.string "TREINADORES excepcionais.\p"
	.string "Mais precisamente, procuro\n"
	.string "especialistas em batalha.\p"
	.string "Então, o que traz você a esta ESCOLA?\n"
	.string "Também é TREINADOR?\p"
	.string "Primeiro, ensine o golpe CUT a um\n"
	.string "POKéMON.\p"
	.string "Se bem me lembro, alguém nesta cidade\n"
	.string "tem CUT.$"

RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown:
	.string "SCOTT: Hmm…\p"
	.string "Não dá para saber o nível dos alunos\n"
	.string "daqui. Mas há potencial.$"

RustboroCity_PokemonSchool_Text_ScottStoneBadge:
	.string "SCOTT: Ah, o que é isso?\p"
	.string "É uma STONE BADGE, não é?\n"
	.string "Impressionante, eu diria.\p"
	.string "Mas, sabe, eu adoraria ter visto você\n"
	.string "batalhar.\p"
	.string "É difícil conhecer um TREINADOR só pela\n"
	.string "INSÍGNIA.$"

RustboroCity_PokemonSchool_Text_ScottMetAlreadyStoneBadge:
	.string "Olá? Já não nos vimos antes? Acho que\n"
	.string "foi em PETALBURG CITY.\p"
	.string "Deixe eu me apresentar. Meu nome é\n"
	.string "SCOTT.\p"
	.string "Viajo por toda parte em busca de\n"
	.string "TREINADORES excepcionais.\p"
	.string "Mais precisamente, procuro\n"
	.string "especialistas em batalha.\p"
	.string "Ah, o que é isso? É uma STONE BADGE, não\n"
	.string "é?\p"
	.string "Impressionante, para quem acabou de\n"
	.string "começar.\p"
	.string "Mas, sabe, eu adoraria ter visto você\n"
	.string "batalhar.\p"
	.string "É difícil conhecer um TREINADOR só pela\n"
	.string "INSÍGNIA.$"

