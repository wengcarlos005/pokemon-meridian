FuchsiaCity_Gym_Frlg_MapScripts::
	.byte 0

FuchsiaCity_Gym_EventScript_Koga::
	famechecker FAMECHECKER_KOGA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_KOGA, FuchsiaCity_Gym_Text_KogaIntro, FuchsiaCity_Gym_Text_KogaDefeat, FuchsiaCity_Gym_EventScript_DefeatedKoga, NO_MUSIC
	goto_if_unset FLAG_GOT_TM06_FROM_KOGA, FuchsiaCity_Gym_EventScript_GiveTM06
	msgbox FuchsiaCity_Gym_Text_KogaPostBattle
	release
	end

FuchsiaCity_Gym_EventScript_DefeatedKoga::
	famechecker FAMECHECKER_KOGA, 1
	clearflag FLAG_HIDE_FAME_CHECKER_KOGA_JOURNAL
	setflag FLAG_DEFEATED_KOGA
	setflag FLAG_BADGE05_GET
	set_gym_trainers_frlg 5
	goto FuchsiaCity_Gym_EventScript_GiveTM06
	end

FuchsiaCity_Gym_EventScript_GiveTM06::
	msgbox FuchsiaCity_Gym_Text_KogaExplainSoulBadge
	checkitemspace ITEM_TM06
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_Gym_EventScript_NoRoomForTM06
	giveitem_msg FuchsiaCity_Gym_Text_ReceivedTM06FromKoga, ITEM_TM06
	setflag FLAG_GOT_TM06_FROM_KOGA
	msgbox FuchsiaCity_Gym_Text_KogaExplainTM06
	release
	end

FuchsiaCity_Gym_EventScript_NoRoomForTM06::
	msgbox FuchsiaCity_Gym_Text_MakeSpaceForThis
	release
	end

FuchsiaCity_Gym_EventScript_Phil::
	trainerbattle_single TRAINER_TAMER_PHIL, FuchsiaCity_Gym_Text_PhilIntro, FuchsiaCity_Gym_Text_PhilDefeat
	msgbox FuchsiaCity_Gym_Text_PhilPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Edgar::
	trainerbattle_single TRAINER_TAMER_EDGAR, FuchsiaCity_Gym_Text_EdgarIntro, FuchsiaCity_Gym_Text_EdgarDefeat
	msgbox FuchsiaCity_Gym_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Kirk::
	trainerbattle_single TRAINER_JUGGLER_KIRK, FuchsiaCity_Gym_Text_KirkIntro, FuchsiaCity_Gym_Text_KirkDefeat
	famechecker FAMECHECKER_KOGA, 2
	msgbox FuchsiaCity_Gym_Text_KirkPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Shawn::
	trainerbattle_single TRAINER_JUGGLER_SHAWN, FuchsiaCity_Gym_Text_ShawnIntro, FuchsiaCity_Gym_Text_ShawnDefeat
	msgbox FuchsiaCity_Gym_Text_ShawnPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Kayden::
	trainerbattle_single TRAINER_JUGGLER_KAYDEN, FuchsiaCity_Gym_Text_KaydenIntro, FuchsiaCity_Gym_Text_KaydenDefeat
	msgbox FuchsiaCity_Gym_Text_KaydenPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_JUGGLER_NATE, FuchsiaCity_Gym_Text_NateIntro, FuchsiaCity_Gym_Text_NateDefeat
	msgbox FuchsiaCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_KOGA, FuchsiaCity_Gym_EventScript_GymGuyPostVictory
	msgbox FuchsiaCity_Gym_Text_GymGuyAdvice
	release
	end

FuchsiaCity_Gym_EventScript_GymGuyPostVictory::
	msgbox FuchsiaCity_Gym_Text_GymGuyPostVictory
	release
	end

FuchsiaCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE05_GET, FuchsiaCity_Gym_EventScript_GymStatuePostVictory
	msgbox FuchsiaCity_Gym_Text_GymStatue
	releaseall
	end

FuchsiaCity_Gym_EventScript_GymStatuePostVictory::
	msgbox FuchsiaCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

FuchsiaCity_Gym_Text_KogaIntro::
	.string "KOGA: Fwahahaha!\p"
	.string "Uma simples criança ousa me desafiar?\p"
	.string "Só de pensar, estremeço de tanto rir!\p"
	.string "Pois bem, conhecerá o verdadeiro terror\n"
	.string "de um mestre ninja.\p"
	.string "O veneno traz a ruína lenta. O sono\n"
	.string "deixa o inimigo indefeso.\p"
	.string "Desespere-se ante o horror dos\n"
	.string "POKéMON do tipo VENENO!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

FuchsiaCity_Gym_Text_KogaDefeat::
	.string "Humpf! Você provou seu valor!\p"
	.string "Tome! Receba a SOULBADGE!$"

FuchsiaCity_Gym_Text_KogaPostBattle::
	.string "Sob o efeito de TOXIC, um POKéMON sofre\n"
	.string "cada vez mais.\p"
	.string "O dano piora conforme a batalha se\n"
	.string "prolonga!\p"
	.string "Certamente vai aterrorizar os inimigos!$"

FuchsiaCity_Gym_Text_KogaExplainSoulBadge::
	.string "Com a SOULBADGE, a DEFESA dos seus\n"
	.string "POKéMON aumenta.\p"
	.string "Ela também permite usar SURF fora de\n"
	.string "batalha.\p"
	.string "Ah! Leve isto também!$"

FuchsiaCity_Gym_Text_ReceivedTM06FromKoga::
	.string "{PLAYER} recebeu o TM06 de KOGA.$"

FuchsiaCity_Gym_Text_KogaExplainTM06::
	.string "Selado no TM06 está TOXIC!\p"
	.string "É uma técnica secreta de uns\n"
	.string "quatrocentos anos.$"

FuchsiaCity_Gym_Text_MakeSpaceForThis::
	.string "Abra espaço para isto!$"

FuchsiaCity_Gym_Text_KaydenIntro::
	.string "Força não é o segredo dos POKéMON.\n"
	.string "Entendeu?\p"
	.string "POKéMON é estratégia!\p"
	.string "Vou mostrar como a estratégia vence a\n"
	.string "força bruta.$"

FuchsiaCity_Gym_Text_KaydenDefeat::
	.string "O quê? Extraordinário!$"

FuchsiaCity_Gym_Text_KaydenPostBattle::
	.string "Então você une músculos e cérebro? Boa\n"
	.string "estratégia!\p"
	.string "É notável para alguém tão jovem.$"

FuchsiaCity_Gym_Text_KirkIntro::
	.string "Já fui mágico, há muito tempo.\p"
	.string "Mas sonhava em ser ninja, então entrei\n"
	.string "neste GINÁSIO.$"

FuchsiaCity_Gym_Text_KirkDefeat::
	.string "Acabaram comigo!$"

FuchsiaCity_Gym_Text_KirkPostBattle::
	.string "Mesmo derrotado, seguirei treinando\n"
	.string "com os ensinamentos de KOGA, meu\l"
	.string "mestre ninja.$"

FuchsiaCity_Gym_Text_NateIntro::
	.string "Quero ver vencer minhas técnicas\n"
	.string "especiais!$"

FuchsiaCity_Gym_Text_NateDefeat::
	.string "Você me enganou!$"

FuchsiaCity_Gym_Text_NatePostBattle::
	.string "Gosto de técnicas de veneno e sono,\n"
	.string "pois o efeito continua após a batalha!$"

FuchsiaCity_Gym_Text_PhilIntro::
	.string "Pare aí!\p"
	.string "As famosas paredes invisíveis de\n"
	.string "FUCHSIA estão irritando você?$"

FuchsiaCity_Gym_Text_PhilDefeat::
	.string "Opa! Você entendeu!$"

FuchsiaCity_Gym_Text_PhilPostBattle::
	.string "Você me impressionou! Tome uma dica!\p"
	.string "Olhe com muita atenção os vãos nas\n"
	.string "paredes invisíveis!$"

FuchsiaCity_Gym_Text_EdgarIntro::
	.string "Também estudo o caminho ninja com o\n"
	.string "Mestre KOGA!\p"
	.string "Os ninjas usam animais há muito tempo!$"

FuchsiaCity_Gym_Text_EdgarDefeat::
	.string "Auu!$"

FuchsiaCity_Gym_Text_EdgarPostBattle::
	.string "Ainda tenho muito a aprender.$"

FuchsiaCity_Gym_Text_ShawnIntro::
	.string "O Mestre KOGA vem de uma longa linhagem\n"
	.string "ninja.\p"
	.string "E você, descende de quem?$"

FuchsiaCity_Gym_Text_ShawnDefeat::
	.string "Você tem mais habilidade do que pensei!$"

FuchsiaCity_Gym_Text_ShawnPostBattle::
	.string "Onde há luz, há sombra!\p"
	.string "Luz e sombra! Qual você escolhe?$"

FuchsiaCity_Gym_Text_GymGuyAdvice::
	.string "E aí, futuro campeão!\p"
	.string "O GINÁSIO de FUCHSIA é cheio de\n"
	.string "truques e paredes invisíveis!\p"
	.string "KOGA parece perto, mas está bloqueado.\p"
	.string "Ache os vãos nas paredes para chegar\n"
	.string "até ele.$"

FuchsiaCity_Gym_Text_GymGuyPostVictory::
	.string "É incrível como os ninjas assustam até\n"
	.string "hoje!$"

FuchsiaCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE FUCHSIA LÍDER:\n"
	.string "KOGA\p"
	.string "TREINADORES VENCEDORES: {RIVAL}$"

FuchsiaCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE FUCHSIA LÍDER:\n"
	.string "KOGA\p"
	.string "TREINADORES VENCEDORES: {RIVAL},\n"
	.string "{PLAYER}$"

