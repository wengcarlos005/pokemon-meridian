ViridianCity_Gym_Frlg_MapScripts::
	.byte 0

ViridianCity_Gym_EventScript_Giovanni::
	famechecker FAMECHECKER_GIOVANNI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_GIOVANNI, ViridianCity_Gym_Text_GiovanniIntro, ViridianCity_Gym_Text_GiovanniDefeat, ViridianCity_Gym_EventScript_DefeatedGiovanni, NO_MUSIC
	goto_if_unset FLAG_GOT_TM26_FROM_GIOVANNI, ViridianCity_Gym_EventScript_GiveTM26
	msgbox ViridianCity_Gym_Text_GiovanniPostBattle
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VIRIDIAN_GIOVANNI
	fadescreen FADE_FROM_BLACK
	release
	end

ViridianCity_Gym_EventScript_DefeatedGiovanni::
	famechecker FAMECHECKER_GIOVANNI, 3
	setflag FLAG_HIDE_MISC_KANTO_ROCKETS
	setflag FLAG_DEFEATED_LEADER_GIOVANNI
	setflag FLAG_BADGE08_GET
	setvar VAR_MAP_SCENE_ROUTE22, 3
	set_gym_trainers_frlg 8
	goto ViridianCity_Gym_EventScript_GiveTM26
	end

ViridianCity_Gym_EventScript_GiveTM26::
	msgbox ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis
	checkitemspace ITEM_TM26
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Gym_EventScript_NoRoomForTM26
	giveitem_msg ViridianCity_Gym_Text_ReceivedTM26FromGiovanni, ITEM_TM26
	setflag FLAG_GOT_TM26_FROM_GIOVANNI
	msgbox ViridianCity_Gym_Text_ExplainTM26
	release
	end

ViridianCity_Gym_EventScript_NoRoomForTM26::
	msgbox ViridianCity_Gym_Text_YouDoNotHaveSpace
	release
	end

ViridianCity_Gym_EventScript_Jason::
	trainerbattle_single TRAINER_TAMER_JASON, ViridianCity_Gym_Text_JasonIntro, ViridianCity_Gym_Text_JasonDefeat
	msgbox ViridianCity_Gym_Text_JasonPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Cole::
	trainerbattle_single TRAINER_TAMER_COLE, ViridianCity_Gym_Text_ColeIntro, ViridianCity_Gym_Text_ColeDefeat
	msgbox ViridianCity_Gym_Text_ColePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Atsushi::
	trainerbattle_single TRAINER_BLACK_BELT_ATSUSHI, ViridianCity_Gym_Text_AtsushiIntro, ViridianCity_Gym_Text_AtsushiDefeat
	msgbox ViridianCity_Gym_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Kiyo::
	trainerbattle_single TRAINER_BLACK_BELT_KIYO, ViridianCity_Gym_Text_KiyoIntro, ViridianCity_Gym_Text_KiyoDefeat
	msgbox ViridianCity_Gym_Text_KiyoPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Takashi::
	trainerbattle_single TRAINER_BLACK_BELT_TAKASHI, ViridianCity_Gym_Text_TakashiIntro, ViridianCity_Gym_Text_TakashiDefeat
	msgbox ViridianCity_Gym_Text_TakashiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Samuel::
	trainerbattle_single TRAINER_COOLTRAINER_SAMUEL, ViridianCity_Gym_Text_SamuelIntro, ViridianCity_Gym_Text_SamuelDefeat
	msgbox ViridianCity_Gym_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Yuji::
	trainerbattle_single TRAINER_COOLTRAINER_YUJI, ViridianCity_Gym_Text_YujiIntro, ViridianCity_Gym_Text_YujiDefeat
	msgbox ViridianCity_Gym_Text_YujiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Warren::
	trainerbattle_single TRAINER_COOLTRAINER_WARREN, ViridianCity_Gym_Text_WarrenIntro, ViridianCity_Gym_Text_WarrenDefeat
	msgbox ViridianCity_Gym_Text_WarrenPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LEADER_GIOVANNI, ViridianCity_Gym_EventScript_GymGuyPostVictory
	msgbox ViridianCity_Gym_Text_GymGuyAdvice
	release
	end

ViridianCity_Gym_EventScript_GymGuyPostVictory::
	famechecker FAMECHECKER_GIOVANNI, 4
	msgbox ViridianCity_Gym_Text_GymGuyPostVictory
	release
	end

ViridianCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, ViridianCity_Gym_EventScript_GymStatuePostVictory
	msgbox ViridianCity_Gym_Text_GymStatue
	releaseall
	end

ViridianCity_Gym_EventScript_GymStatuePostVictory::
	msgbox ViridianCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

ViridianCity_Gym_Text_GiovanniIntro::
	.string "Fwahahaha! Boas-vindas ao meu\n"
	.string "esconderijo!\p"
	.string "Será assim até eu devolver à EQUIPE\n"
	.string "ROCKET sua antiga glória.\p"
	.string "Mas você me encontrou de novo. Que\n"
	.string "seja. Desta vez, não vou me conter!\p"
	.string "Mais uma vez, enfrente GIOVANNI, o\n"
	.string "maior dos TREINADORES!{PLAY_BGM}{MUS_RG_ENCOUNTER_ROCKET}$"

ViridianCity_Gym_Text_GiovanniDefeat::
	.string "Ha! Foi uma luta realmente intensa. Você\n"
	.string "venceu!\p"
	.string "Como prova, aqui está a EARTHBADGE! {PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}$"

ViridianCity_Gym_Text_GiovanniPostBattle::
	.string "Depois de perder assim, não posso\n"
	.string "encarar meus seguidores. Traí a\l"
	.string "confiança deles.\p"
	.string "De hoje em diante, a EQUIPE ROCKET\n"
	.string "acabou para sempre!\p"
	.string "Quanto a mim, dedicarei a vida ao treino\n"
	.string "outra vez.\p"
	.string "Um dia nos veremos de novo! Adeus!$"

ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis::
	.string "Com a EARTHBADGE, POKéMON de qualquer\n"
	.string "nível obedecem sem questionar.\p"
	.string "Ela prova que você domina a arte dos\n"
	.string "POKéMON.\p"
	.string "Com ela, pode desafiar a LIGA POKéMON.\p"
	.string "Leve também este TM.\p"
	.string "Considere-o um presente para o seu\n"
	.string "desafio à LIGA POKéMON.$"

ViridianCity_Gym_Text_ReceivedTM26FromGiovanni::
	.string "{PLAYER} recebeu o TM26 de GIOVANNI.$"

ViridianCity_Gym_Text_ExplainTM26::
	.string "O TM26 contém EARTHQUAKE.\p"
	.string "É um ataque poderoso que causa um\n"
	.string "enorme tremor.\p"
	.string "Eu o criei quando comandava o GINÁSIO\n"
	.string "daqui, há muito tempo…$"

ViridianCity_Gym_Text_YouDoNotHaveSpace::
	.string "Você não tem espaço para isto!$"

ViridianCity_Gym_Text_YujiIntro::
	.string "Heh! Você já deve estar perdendo o\n"
	.string "fôlego!$"

ViridianCity_Gym_Text_YujiDefeat::
	.string "Acabou meu gás!$"

ViridianCity_Gym_Text_YujiPostBattle::
	.string "Vai precisar de força para acompanhar\n"
	.string "nosso LÍDER.$"

ViridianCity_Gym_Text_AtsushiIntro::
	.string "Rrrroar! Estou ficando furioso!$"

ViridianCity_Gym_Text_AtsushiDefeat::
	.string "Wargh!$"

ViridianCity_Gym_Text_AtsushiPostBattle::
	.string "Ainda não sou digno!$"

ViridianCity_Gym_Text_JasonIntro::
	.string "POKéMON e eu fazemos uma música\n"
	.string "maravilhosa juntos!$"

ViridianCity_Gym_Text_JasonDefeat::
	.string "Vocês estão em perfeita harmonia!$"

ViridianCity_Gym_Text_JasonPostBattle::
	.string "Você sabe quem é o nosso LÍDER?$"

ViridianCity_Gym_Text_KiyoIntro::
	.string "O karatê é a forma suprema das artes\n"
	.string "marciais!$"

ViridianCity_Gym_Text_KiyoDefeat::
	.string "Aiyah!$"

ViridianCity_Gym_Text_KiyoPostBattle::
	.string "Se meus POKéMON fossem tão bons de\n"
	.string "karatê quanto eu…$"

ViridianCity_Gym_Text_WarrenIntro::
	.string "Quem tem talento de verdade vence com\n"
	.string "estilo.$"

ViridianCity_Gym_Text_WarrenDefeat::
	.string "Perdi o controle!$"

ViridianCity_Gym_Text_WarrenPostBattle::
	.string "O LÍDER vai brigar comigo por perder\n"
	.string "assim…$"

ViridianCity_Gym_Text_TakashiIntro::
	.string "Eu sou o REI DO KARATÊ! Seu destino\n"
	.string "está em minhas mãos!$"

ViridianCity_Gym_Text_TakashiDefeat::
	.string "Aiá!$"

ViridianCity_Gym_Text_TakashiPostBattle::
	.string "A LIGA POKéMON? Você? Não se ache\n"
	.string "tanto!$"

ViridianCity_Gym_Text_ColeIntro::
	.string "Seus POKéMON vão tremer com o estalo\n"
	.string "do meu chicote!$"

ViridianCity_Gym_Text_ColeDefeat::
	.string "Aiê! Levei uma chicotada!$"

ViridianCity_Gym_Text_ColePostBattle::
	.string "Espere! Eu só me descuidei!$"

ViridianCity_Gym_Text_SamuelIntro::
	.string "O GINÁSIO de VIRIDIAN ficou fechado\n"
	.string "por muito tempo.\p"
	.string "Mas agora nosso LÍDER voltou!$"

ViridianCity_Gym_Text_SamuelDefeat::
	.string "Fui derrotado?$"

ViridianCity_Gym_Text_SamuelPostBattle::
	.string "Você só pode ir à LIGA POKéMON se\n"
	.string "vencer nosso LÍDER!$"

ViridianCity_Gym_Text_GymGuyAdvice::
	.string "E aí, futuro campeão!\p"
	.string "Nem eu sei quem é o LÍDER de VIRIDIAN.\p"
	.string "Mas uma coisa é certa: será o mais\n"
	.string "difícil de todos os LÍDERES.\p"
	.string "E ouvi dizer que os TREINADORES daqui\n"
	.string "gostam do tipo TERRA.$"

ViridianCity_Gym_Text_GymGuyPostVictory::
	.string "Estou de queixo caído! GIOVANNI era o\n"
	.string "LÍDER do GINÁSIO de VIRIDIAN?$"

ViridianCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE VIRIDIAN LÍDER: ?\p"
	.string "TREINADORES VENCEDORES: {RIVAL}$"

ViridianCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE VIRIDIAN LÍDER:\n"
	.string "GIOVANNI\p"
	.string "TREINADORES VENCEDORES: {RIVAL},\n"
	.string "{PLAYER}$"

