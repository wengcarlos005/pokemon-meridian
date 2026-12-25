Route24_Frlg_MapScripts::
	.byte 0

Route24_EventScript_Rocket::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_ROUTE24, 1, Route24_EventScript_RocketPostBattle
	msgbox Route24_Text_JustEarnedFabulousPrize
	checkitemspace ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, Route24_EventScript_NoRoomForNugget
	call Route24_EventScript_BattleRocket
	release
	end

Route24_EventScript_NoRoomForNugget::
	msgbox Route24_Text_YouDontHaveAnyRoom
	release
	end

Route24_EventScript_RocketPostBattle::
	msgbox Route24_Text_YoudBecomeTopRocketLeader
	release
	end

Route24_EventScript_RocketTriggerLeft::
	lockall
	setvar VAR_TEMP_1, 0
	goto Route24_EventScript_RocketTrigger
	end

Route24_EventScript_RocketTriggerRight::
	lockall
	setvar VAR_TEMP_1, 1
	goto Route24_EventScript_RocketTrigger
	end

Route24_EventScript_RocketTrigger::
	textcolor NPC_TEXT_COLOR_MALE
	call_if_eq VAR_TEMP_1, 0, Route24_EventScript_RocketApproachPlayer
	call_if_eq VAR_TEMP_1, 1, Route24_EventScript_RocketMotionToPlayer
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Route24_Text_JustEarnedFabulousPrize
	checkitemspace ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, Route24_EventScript_NoRoomForNuggetTrigger
	call Route24_EventScript_BattleRocket
	releaseall
	end

Route24_EventScript_BattleRocket::
	giveitem_msg Route24_Text_ReceivedNuggetFromMysteryTrainer, ITEM_NUGGET
	message Route24_Text_JoinTeamRocket
	waitmessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	waitbuttonpress
	setvar VAR_LAST_TALKED, LOCALID_ROUTE24_ROCKET
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_6, Route24_Text_RocketDefeat
	msgbox Route24_Text_YoudBecomeTopRocketLeader
	setvar VAR_MAP_SCENE_ROUTE24, 1
	return

Route24_EventScript_RocketApproachPlayer::
	applymovement LOCALID_ROUTE24_ROCKET, Route24_Movement_RocketApproachPlayer
	waitmovement 0
	return

Route24_EventScript_RocketMotionToPlayer::
	applymovement LOCALID_ROUTE24_ROCKET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

Route24_EventScript_NoRoomForNuggetTrigger::
	msgbox Route24_Text_YouDontHaveAnyRoom
	closemessage
	applymovement LOCALID_PLAYER, Route24_Movement_WalkDown
	waitmovement 0
	call_if_eq VAR_TEMP_1, 0, Route24_EventScript_RocketWalkBackToPos
	release
	end

Route24_EventScript_RocketWalkBackToPos::
	applymovement LOCALID_ROUTE24_ROCKET, Route24_Movement_RocketWalkBackToPos
	waitmovement 0
	return

Route24_Movement_RocketApproachPlayer::
	walk_left
	step_end

Route24_Movement_RocketWalkBackToPos::
	walk_right
	walk_in_place_faster_left
	step_end

Route24_Movement_WalkDown::
	walk_down
	step_end

Route24_Text_JustEarnedFabulousPrize::
	.string "Parabéns! Você venceu os nossos cinco\n"
	.string "TREINADORES!\p"
	.string "E ganhou um prêmio fabuloso!$"

Route24_Text_ReceivedNuggetFromMysteryTrainer::
	.string "{PLAYER} recebeu uma NUGGET do\n"
	.string "TREINADOR misterioso!$"

Route24_Text_YouDontHaveAnyRoom::
	.string "Você não tem espaço!$"

Route24_Text_JoinTeamRocket::
	.string "A propósito, que tal entrar para a\n"
	.string "EQUIPE ROCKET?\p"
	.string "Somos criminosos profissionais\n"
	.string "especializados em POKéMON!\p"
	.string "Quer entrar?\p"
	.string "Tem certeza?\p"
	.string "Vamos, junte-se a nós!\p"
	.string "Estou mandando entrar!\p"
	.string "…Certo, você precisa de um\n"
	.string "empurrãozinho!\p"
	.string "Vou fazer uma oferta que você não pode\n"
	.string "recusar!$"

Route24_Text_RocketDefeat::
	.string "Argh! Você é bom nisso!$"

Route24_Text_YoudBecomeTopRocketLeader::
	.string "Com o seu talento, você seria um dos\n"
	.string "chefes da EQUIPE ROCKET.\p"
	.string "Pense na oportunidade! Não jogue esta\n"
	.string "chance fora.$"

Route24_Text_ShaneIntro::
	.string "Vi a sua façanha daqui da grama!$"

Route24_Text_ShaneDefeat::
	.string "Bem que eu imaginei!$"

Route24_Text_ShanePostBattle::
	.string "Eu me escondi porque as pessoas da\n"
	.string "ponte me assustaram.$"

Route24_Text_EthanIntro::
	.string "Certo! Eu sou o número 5! Vou acabar\n"
	.string "com você!$"

Route24_Text_EthanDefeat::
	.string "Nossa! É demais!$"

Route24_Text_EthanPostBattle::
	.string "Fiz o melhor que pude. Não me arrependo\n"
	.string "de nada!$"

Route24_Text_ReliIntro::
	.string "Eu sou a número 4! Já cansou?$"

Route24_Text_ReliDefeat::
	.string "Eu também perdi!$"

Route24_Text_ReliPostBattle::
	.string "Fiz o melhor que pude, então não me\n"
	.string "arrependo!$"

Route24_Text_TimmyIntro::
	.string "Aqui está o número 3! Não vai ser fácil!$"

Route24_Text_TimmyDefeat::
	.string "Ai! Que surra!$"

Route24_Text_TimmyPostBattle::
	.string "Fiz o melhor que pude. Não me arrependo\n"
	.string "de nada!$"

Route24_Text_AliIntro::
	.string "Sou a segunda! Agora é sério!$"

Route24_Text_AliDefeat::
	.string "Como eu pude perder?$"

Route24_Text_AliPostBattle::
	.string "Fiz o melhor que pude. Não me arrependo\n"
	.string "de nada!$"

Route24_Text_CaleIntro::
	.string "Esta é a famosa NUGGET BRIDGE!\p"
	.string "Vença nós cinco e ganhe um prêmio\n"
	.string "fabuloso!\p"
	.string "Acha que consegue?$"

Route24_Text_CaleDefeat::
	.string "Uhu! Mandou bem!$"

Route24_Text_CalePostBattle::
	.string "Fiz o melhor que pude. Não me arrependo\n"
	.string "de nada!$"
