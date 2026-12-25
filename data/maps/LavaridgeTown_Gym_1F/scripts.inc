LavaridgeTown_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_Gym_1F_OnTransition
	.byte 0

LavaridgeTown_Gym_1F_OnTransition:
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	call LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers
	end

@ Unclear where/if these temp vars are getting checked
LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars::
	setvar VAR_TEMP_B, 0
	setvar VAR_TEMP_C, 0
	setvar VAR_TEMP_D, 0
	setvar VAR_TEMP_E, 0
	setvar VAR_TEMP_F, 0
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar
	setvar VAR_TEMP_B, 1
LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar
	setvar VAR_TEMP_C, 1
LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar
	setvar VAR_TEMP_D, 1
LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars
	setvar VAR_TEMP_E, 1
LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars::
	return

LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers::
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald
	setobjectmovementtype LOCALID_COLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle
	setobjectmovementtype LOCALID_GERALD, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle
	setobjectmovementtype LOCALID_AXLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers
	setobjectmovementtype LOCALID_DANIELLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers::
	return

LavaridgeTown_Gym_1F_EventScript_Flannery::
	trainerbattle_single TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryIntro, LavaridgeTown_Gym_1F_Text_FlanneryDefeat, LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_Gym_1F_EventScript_FlanneryRematch
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, LavaridgeTown_Gym_1F_EventScript_GiveOverheat2
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostBattle, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated::
	message LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_WHITEOUT_TO_LAVARIDGE
	setflag FLAG_DEFEATED_LAVARIDGE_GYM
	setflag FLAG_BADGE04_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 4
	call Common_EventScript_SetGymTrainers
	setflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	setvar VAR_LAVARIDGE_TOWN_STATE, 1
	call LavaridgeTown_Gym_1F_EventScript_GiveOverheat
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox LavaridgeTown_Gym_1F_Text_RegisteredFlannery, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_FLANNERY_MATCH_CALL
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat2::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	return

LavaridgeTown_Gym_1F_EventScript_FlanneryRematch::
	trainerbattle_rematch_double TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryPreRematch, LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat, LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostRematch, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Cole::
	trainerbattle_lavaridge LOCALID_COLE, TRAINER_COLE, LavaridgeTown_Gym_1F_Text_ColeIntro, LavaridgeTown_Gym_1F_Text_ColeDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	end

LavaridgeTown_Gym_EventScript_CheckTrainerScript::
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	release
	special ShouldTryGetTrainerScript
	goto_if_eq VAR_RESULT, 1, EventScript_GotoTrainerScript
	end

LavaridgeTown_Gym_1F_EventScript_Axle::
	trainerbattle_lavaridge LOCALID_AXLE, TRAINER_AXLE, LavaridgeTown_Gym_1F_Text_AxleIntro, LavaridgeTown_Gym_1F_Text_AxleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_AxlePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Keegan::
	trainerbattle_lavaridge LOCALID_KEEGAN, TRAINER_KEEGAN, LavaridgeTown_Gym_B1F_Text_KeeganIntro, LavaridgeTown_Gym_B1F_Text_KeeganDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_KeeganPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Danielle::
	trainerbattle_lavaridge LOCALID_DANIELLE, TRAINER_DANIELLE, LavaridgeTown_Gym_1F_Text_DanielleIntro, LavaridgeTown_Gym_1F_Text_DanielleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_DaniellePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Gerald::
	trainerbattle_lavaridge LOCALID_GERALD, TRAINER_GERALD, LavaridgeTown_Gym_1F_Text_GeraldIntro, LavaridgeTown_Gym_1F_Text_GeraldDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_GeraldPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jace::
	trainerbattle_lavaridge LOCALID_JACE, TRAINER_JACE, LavaridgeTown_Gym_B1F_Text_JaceIntro, LavaridgeTown_Gym_B1F_Text_JaceDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JacePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jeff::
	trainerbattle_lavaridge LOCALID_JEFF, TRAINER_JEFF, LavaridgeTown_Gym_B1F_Text_JeffIntro, LavaridgeTown_Gym_B1F_Text_JeffDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JeffPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Eli::
	trainerbattle_lavaridge LOCALID_ELI, TRAINER_ELI, LavaridgeTown_Gym_B1F_Text_EliIntro, LavaridgeTown_Gym_B1F_Text_EliDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_EliPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory
	msgbox LavaridgeTown_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox LavaridgeTown_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_GymStatueCertified::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_EventScript_GymStatue::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_Text_GymGuideAdvice:
	.string "E aí, tudo bem, futuro CAMPEÃO\n"
	.string "{PLAYER}?\p"
	.string "FLANNERY, a LÍDER de LAVARIDGE, usa\n"
	.string "POKéMON do tipo FOGO.\p"
	.string "A paixão dela pelos POKéMON queima mais\n"
	.string "que um vulcão.\p"
	.string "Não chegue muito perto, ou vai se\n"
	.string "queimar! Jogue água nela e vá com tudo!$"

LavaridgeTown_Gym_1F_Text_GymGuidePostVictory:
	.string "Ufa! Que batalha escaldante!$"

LavaridgeTown_Gym_1F_Text_ColeIntro:
	.string "Aiaiaiai! Ui, que quente!$"

LavaridgeTown_Gym_1F_Text_ColeDefeat:
	.string "O suor nos olhos me cegou…$"

LavaridgeTown_Gym_1F_Text_ColePostBattle:
	.string "Ficar enterrado na areia quente melhora\n"
	.string "a circulação.\p"
	.string "É bom para dor nas juntas.$"

LavaridgeTown_Gym_1F_Text_AxleIntro:
	.string "Estou tentando aliviar o estresse. Não\n"
	.string "venha me estressar!$"

LavaridgeTown_Gym_1F_Text_AxleDefeat:
	.string "Tomara que a FLANNERY queime você!$"

LavaridgeTown_Gym_1F_Text_AxlePostBattle:
	.string "Aaah… Ufa…\p"
	.string "Ficar tempo demais na areia quente\n"
	.string "cansa…$"

LavaridgeTown_Gym_B1F_Text_KeeganIntro:
	.string "Você já deve estar cansado. Quer\n"
	.string "descansar na areia quente, não quer?\p"
	.string "Mas saiba que manter a força de\n"
	.string "vontade é essencial para um TREINADOR.$"

LavaridgeTown_Gym_B1F_Text_KeeganDefeat:
	.string "Quem brinca com fogo se queima…$"

LavaridgeTown_Gym_B1F_Text_KeeganPostBattle:
	.string "Seu talento é real… Mas nossa LÍDER\n"
	.string "FLANNERY é forte.\p"
	.string "Se não tomar cuidado, vai se queimar\n"
	.string "feio.$"

LavaridgeTown_Gym_1F_Text_GeraldIntro:
	.string "Seus POKéMON aguentam um calor de 200\n"
	.string "graus?$"

LavaridgeTown_Gym_1F_Text_GeraldDefeat:
	.string "Não queimou o bastante…$"

LavaridgeTown_Gym_1F_Text_GeraldPostBattle:
	.string "O magma passa fácil dos 200 graus.\p"
	.string "Seus POKéMON me venceram, então devem\n"
	.string "sobreviver ao magma.$"

LavaridgeTown_Gym_1F_Text_DanielleIntro:
	.string "Hã… Tá, eu batalho com você.$"

LavaridgeTown_Gym_1F_Text_DanielleDefeat:
	.string "Ah, mas você é forte demais.$"

LavaridgeTown_Gym_1F_Text_DaniellePostBattle:
	.string "Vou ser uma TREINADORA linda e forte\n"
	.string "igual à FLANNERY.$"

LavaridgeTown_Gym_B1F_Text_JaceIntro:
	.string "Anda, mexa-se! Vamos antes que meu\n"
	.string "ânimo esfrie!$"

LavaridgeTown_Gym_B1F_Text_JaceDefeat:
	.string "Está tão quente, e meu coração virou\n"
	.string "gelo…$"

LavaridgeTown_Gym_B1F_Text_JacePostBattle:
	.string "Com esse espírito ardente, talvez você\n"
	.string "tenha chance contra nossa LÍDER.$"

LavaridgeTown_Gym_B1F_Text_JeffIntro:
	.string "Vê como as chamas ardem? Elas crepitam\n"
	.string "à espera da minha vitória!$"

LavaridgeTown_Gym_B1F_Text_JeffDefeat:
	.string "Alguma coisa não deu certo.$"

LavaridgeTown_Gym_B1F_Text_JeffPostBattle:
	.string "E daí? E daí, eu digo! Eu ando descalço\n"
	.string "sobre brasas!\p"
	.string "…Nem pense em tentar!$"

LavaridgeTown_Gym_B1F_Text_EliIntro:
	.string "Amo as montanhas, mas amo ainda mais os\n"
	.string "vulcões.$"

LavaridgeTown_Gym_B1F_Text_EliDefeat:
	.string "Bem, parece que perdi sem nunca estar\n"
	.string "no controle.$"

LavaridgeTown_Gym_B1F_Text_EliPostBattle:
	.string "Fiquei aqui porque virei fã do poder da\n"
	.string "FLANNERY.\p"
	.string "Hehehehe.$"

LavaridgeTown_Gym_1F_Text_FlanneryIntro:
	.string "Boas-vindas… Não, espere.\p"
	.string "Pobre TREINADOR, que bom que chegou\n"
	.string "até aqui!\p"
	.string "A mim foi confiado o… Não, espere.\p"
	.string "Eu sou FLANNERY, a LÍDER deste\n"
	.string "GINÁSIO!\p"
	.string "Hã… Não ouse me subestimar, embora eu\n"
	.string "seja LÍDER há pouco tempo!\p"
	.string "Com a arte que herdei do meu avô, eu\n"
	.string "vou, hã… mostrar os golpes quentes que\l"
	.string "aprimoramos nesta terra!$"

LavaridgeTown_Gym_1F_Text_FlanneryDefeat:
	.string "Ah… Acho que me esforcei demais…\p"
	.string "E-eu virei LÍDER há pouco tempo.\p"
	.string "Tentei demais ser alguém que não sou.\p"
	.string "Preciso fazer as coisas do meu jeito.\n"
	.string "Senão, meus POKéMON ficam confusos.\p"
	.string "Obrigada por me ensinar isso. Você\n"
	.string "merece isto.$"

LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge:
	.string "{PLAYER} recebeu a HEAT BADGE de\n"
	.string "FLANNERY.$"

LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis:
	.string "Com a HEAT BADGE, todos os POKéMON até\n"
	.string "o nível 50 obedecem, mesmo os de troca.\p"
	.string "E eles podem usar o golpe de HM\n"
	.string "STRENGTH fora de batalha.\p"
	.string "Isto é um sinal da minha gratidão.\n"
	.string "Aceite sem vergonha!$"

LavaridgeTown_Gym_1F_Text_ExplainOverheat:
	.string "O TM50 contém OVERHEAT.\p"
	.string "Ele causa um dano enorme no adversário.\p"
	.string "Mas também reduz muito o ATQ. ESP. de\n"
	.string "quem usa. Talvez não sirva para\l"
	.string "batalhas longas.$"

LavaridgeTown_Gym_1F_Text_RegisteredFlannery:
	.string "A LÍDER FLANNERY foi registrada no\n"
	.string "POKéNAV.$"

LavaridgeTown_Gym_1F_Text_FlanneryPostBattle:
	.string "Seu poder me lembra alguém…\p"
	.string "Ah! Já sei! Você batalha como o NORMAN,\n"
	.string "o LÍDER de PETALBURG.$"

LavaridgeTown_Gym_1F_Text_GymStatue:
	.string "GINÁSIO POKéMON DE LAVARIDGE TOWN$"

LavaridgeTown_Gym_1F_Text_GymStatueCertified:
	.string "GINÁSIO POKéMON DE LAVARIDGE TOWN\p"
	.string "TREINADORES APROVADOS POR FLANNERY:\n"
	.string "{PLAYER}$"

LavaridgeTown_Gym_1F_Text_FlanneryPreRematch:
	.string "FLANNERY: Uma derrota não vai me\n"
	.string "abater.\p"
	.string "Amo os POKéMON. Amo batalhar. E… amo\n"
	.string "este GINÁSIO!\p"
	.string "Vamos trocar golpes superquentes de\n"
	.string "novo!$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat:
	.string "Ufa! Quase entrei em erupção!$"

LavaridgeTown_Gym_1F_Text_FlanneryPostRematch:
	.string "FLANNERY: Perdi, mas estou totalmente\n"
	.string "satisfeita.\p"
	.string "Não é sempre que tenho uma batalha tão\n"
	.string "quente.\p"
	.string "Vamos repetir qualquer dia!$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons:
	.string "FLANNERY: Uma derrota não vai me\n"
	.string "abater.\p"
	.string "Amo os POKéMON. Amo batalhar. E… amo\n"
	.string "este GINÁSIO!\p"
	.string "Vamos trocar golpes superquentes de\n"
	.string "novo!\p"
	.string "Ah, espere. Só tem um POKéMON em\n"
	.string "condições?\p"
	.string "Odeio dizer isso, mas venha com pelo\n"
	.string "menos dois POKéMON.$"
