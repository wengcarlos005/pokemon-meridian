MossdeepCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_Gym_OnLoad
	.byte 0

@ NOTE: Mossdeep Gym was redesigned between R/S and E. Leftover (and now functionally unused) scripts are commented below

MossdeepCity_Gym_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower since it can collide with moving statues
	end

@ All the below checks are leftover from RS. FLAG_MOSSDEEP_GYM_SWITCH_X is never set
MossdeepCity_Gym_OnLoad:
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_SetSwitch1Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_CheckSwitch2::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_SetSwitch2Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_CheckSwitch3::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_SetSwitch3Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_CheckSwitch4::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_SetSwitch4Metatiles
	end

@ All the below set metatile scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_SetSwitch1Metatiles::
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_SetSwitch2Metatiles::
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_SetSwitch3Metatiles::
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_SetSwitch4Metatiles::
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	end

MossdeepCity_Gym_EventScript_TateAndLiza::
	trainerbattle_double TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_TateAndLizaIntro, MossdeepCity_Gym_Text_TateAndLizaDefeat, MossdeepCity_Gym_Text_TateAndLizaNeedTwoMons, MossdeepCity_Gym_EventScript_TateAndLizaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_Gym_EventScript_TateAndLizaRematch
	goto_if_unset FLAG_RECEIVED_TM_CALM_MIND, MossdeepCity_Gym_EventScript_GiveCalmMind2
	msgbox MossdeepCity_Gym_Text_TateAndLizaPostBattle, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_TateAndLizaDefeated::
	message MossdeepCity_Gym_Text_ReceivedMindBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox MossdeepCity_Gym_Text_ExplainMindBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_MOSSDEEP_GYM
	setflag FLAG_BADGE07_GET
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	clearflag FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY
	clearflag FLAG_UNKNOWN_0x393
	setvar VAR_0x8008, 7
	call Common_EventScript_SetGymTrainers
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS
	clearflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN
	setvar VAR_MOSSDEEP_CITY_STATE, 1
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_STEVEN
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 1
	call MossdeepCity_Gym_EventScript_GiveCalmMind
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MossdeepCity_Gym_Text_RegisteredTateAndLiza, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_TATE_AND_LIZA_MATCH_CALL
	release
	end

MossdeepCity_Gym_EventScript_GiveCalmMind2::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	release
	end

MossdeepCity_Gym_EventScript_GiveCalmMind::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	return

MossdeepCity_Gym_EventScript_TateAndLizaRematch::
	trainerbattle_rematch_double TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_TateAndLizaPreRematch, MossdeepCity_Gym_Text_TateAndLizaRematchDefeat, MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons
	msgbox MossdeepCity_Gym_Text_TateAndLizaPostRematch, MSGBOX_AUTOCLOSE
	end

@ All the below switch scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_Switch1::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_ClearSwitch1
	setflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed::
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

MossdeepCity_Gym_EventScript_ClearSwitch1::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch2::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_ClearSwitch2
	setflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch2::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Down, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch3::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_ClearSwitch3
	setflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch3::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch4::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_ClearSwitch4
	setflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch4::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_WarpToEntrance::
	lockall
	warpmossdeepgym MAP_MOSSDEEP_CITY_GYM, 7, 30
	waitstate
	releaseall
	end

MossdeepCity_Gym_EventScript_Preston::
	trainerbattle_single TRAINER_PRESTON, MossdeepCity_Gym_Text_PrestonIntro, MossdeepCity_Gym_Text_PrestonDefeat
	msgbox MossdeepCity_Gym_Text_PrestonPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Virgil::
	trainerbattle_single TRAINER_VIRGIL, MossdeepCity_Gym_Text_VirgilIntro, MossdeepCity_Gym_Text_VirgilDefeat
	msgbox MossdeepCity_Gym_Text_VirgilPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Blake::
	trainerbattle_single TRAINER_BLAKE, MossdeepCity_Gym_Text_BlakeIntro, MossdeepCity_Gym_Text_BlakeDefeat
	msgbox MossdeepCity_Gym_Text_BlakePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Hannah::
	trainerbattle_single TRAINER_HANNAH, MossdeepCity_Gym_Text_HannahIntro, MossdeepCity_Gym_Text_HannahDefeat
	msgbox MossdeepCity_Gym_Text_HannahPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Samantha::
	trainerbattle_single TRAINER_SAMANTHA, MossdeepCity_Gym_Text_SamanthaIntro, MossdeepCity_Gym_Text_SamanthaDefeat
	msgbox MossdeepCity_Gym_Text_SamanthaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Maura::
	trainerbattle_single TRAINER_MAURA, MossdeepCity_Gym_Text_MauraIntro, MossdeepCity_Gym_Text_MauraDefeat
	msgbox MossdeepCity_Gym_Text_MauraPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Sylvia::
	trainerbattle_single TRAINER_SYLVIA, MossdeepCity_Gym_Text_SylviaIntro, MossdeepCity_Gym_Text_SylviaDefeat
	msgbox MossdeepCity_Gym_Text_SylviaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_NATE, MossdeepCity_Gym_Text_NateIntro, MossdeepCity_Gym_Text_NateDefeat
	msgbox MossdeepCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Macey::
	trainerbattle_single TRAINER_MACEY, MossdeepCity_Gym_Text_MaceyIntro, MossdeepCity_Gym_Text_MaceyDefeat
	msgbox MossdeepCity_Gym_Text_MaceyPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Clifford::
	trainerbattle_single TRAINER_CLIFFORD, MossdeepCity_Gym_Text_CliffordIntro, MossdeepCity_Gym_Text_CliffordDefeat
	msgbox MossdeepCity_Gym_Text_CliffordPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nicholas::
	trainerbattle_single TRAINER_NICHOLAS, MossdeepCity_Gym_Text_NicholasIntro, MossdeepCity_Gym_Text_NicholasDefeat
	msgbox MossdeepCity_Gym_Text_NicholasPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Kathleen::
	trainerbattle_single TRAINER_KATHLEEN, MossdeepCity_Gym_Text_KathleenIntro, MossdeepCity_Gym_Text_KathleenDefeat
	msgbox MossdeepCity_Gym_Text_KathleenPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MOSSDEEP_GYM, MossdeepCity_Gym_EventScript_GymGuidePostVictory
	msgbox MossdeepCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_GymGuidePostVictory::
	msgbox MossdeepCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ Leftover from RS, functionally unused
MossdeepCity_Gym_Movement_WaitAfterSwitchUse:
	delay_16
	delay_16
	step_end

MossdeepCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_GymStatueCertified::
	msgbox MossdeepCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_GymStatue::
	msgbox MossdeepCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_YellowFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 0
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_BlueFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 1
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_GreenFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 2
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_PurpleFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 3
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_RedFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 4
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_Text_GymGuideAdvice:
	.string "E aí, tudo bem, futuro CAMPEÃO\n"
	.string "{PLAYER}?\p"
	.string "Os LÍDERES daqui usam POKéMON\n"
	.string "HPÍQUICOS.\p"
	.string "Se usar POKéMON LUTADORES ou\n"
	.string "VENENOSOS, vão sofrer um dano horrível!\p"
	.string "E ainda vêm com ataques combinados\n"
	.string "incríveis.\p"
	.string "Para vencer, mostre como você e seus\n"
	.string "POKéMON são unidos. Vá com tudo!$"

MossdeepCity_Gym_Text_GymGuidePostVictory:
	.string "Uau, você é impressionante! Que grande\n"
	.string "TREINADOR!$"

MossdeepCity_Gym_Text_PrestonIntro:
	.string "A batalha depende da força do espírito!\n"
	.string "Quem tem espírito fraco nunca vence!$"

MossdeepCity_Gym_Text_PrestonDefeat:
	.string "Perdi! Preciso temperar meu espírito de\n"
	.string "novo!$"

MossdeepCity_Gym_Text_PrestonPostBattle:
	.string "Quem hesita perde. Fica o aviso.$"

MossdeepCity_Gym_Text_VirgilIntro:
	.string "Deixe eu ver seu talento!$"

MossdeepCity_Gym_Text_VirgilDefeat:
	.string "Você tem um talento espetacular!$"

MossdeepCity_Gym_Text_VirgilPostBattle:
	.string "Se há prodígios no mundo, são os nossos\n"
	.string "LÍDERES!\p"
	.string "Mas talvez você tenha ainda mais\n"
	.string "talento que eles…$"

MossdeepCity_Gym_Text_BlakeIntro:
	.string "Fufufufu… Veja eu levitar uma POKé\n"
	.string "BOLA com a mente!\p"
	.string "Wrooooooooaaaar! … … … … … … …\p"
	.string "Às vezes estou fora de sintonia…$"

MossdeepCity_Gym_Text_BlakeDefeat:
	.string "Minha batalha também está fora de\n"
	.string "sintonia!$"

MossdeepCity_Gym_Text_BlakePostBattle:
	.string "A POKé BOLA era pesada demais. Mas este\n"
	.string "tufo de poeira…\p"
	.string "Whoooooooooooooooh! … … … … … …\p"
	.string "Não, não é trapaça! Eu não soprei! Juro!$"

MossdeepCity_Gym_Text_HannahIntro:
	.string "Quando perder para mim, não se culpe.\p"
	.string "Você não é fraco: eu é que sou forte\n"
	.string "demais!$"

MossdeepCity_Gym_Text_HannahDefeat:
	.string "Você é forte demais!$"

MossdeepCity_Gym_Text_HannahPostBattle:
	.string "Não vou me abater por perder. Só\n"
	.string "preciso treinar mais.\p"
	.string "Pensamento positivo: esse é meu ponto\n"
	.string "forte!$"

MossdeepCity_Gym_Text_SamanthaIntro:
	.string "Eu vejo… Vejo o seu futuro…\p"
	.string "Se me vencer, conto o que vi!$"

MossdeepCity_Gym_Text_SamanthaDefeat:
	.string "Eu me rendo!$"

MossdeepCity_Gym_Text_SamanthaPostBattle:
	.string "Você terá uma batalha tremendamente\n"
	.string "intensa com nossos LÍDERES…\p"
	.string "O resultado… Isso você não vai ouvir de\n"
	.string "mim!$"

MossdeepCity_Gym_Text_MauraIntro:
	.string "Os caminhos que percorreu… O que você\n"
	.string "viveu…\p"
	.string "Venha com tudo o que aprendeu!$"

MossdeepCity_Gym_Text_MauraDefeat:
	.string "Você trilhou um caminho de grandeza!$"

MossdeepCity_Gym_Text_MauraPostBattle:
	.string "Um futuro brilhante espera quem se\n"
	.string "esforçou.\p"
	.string "Para quem ficou à toa, só há desespero\n"
	.string "no fim.\p"
	.string "Tudo o que vai, volta…$"

MossdeepCity_Gym_Text_SylviaIntro:
	.string "Vou vencer, mesmo arriscando a vida!$"

MossdeepCity_Gym_Text_SylviaDefeat:
	.string "O que você faz… me horroriza…$"

MossdeepCity_Gym_Text_SylviaPostBattle:
	.string "Como ousa me vencer…\p"
	.string "Não será culpa minha se algo horrível\n"
	.string "lhe acontecer…$"

MossdeepCity_Gym_Text_NateIntro:
	.string "Hohoho.\p"
	.string "Preciso mostrar como o tipo HPÍQUICO é\n"
	.string "persistente.$"

MossdeepCity_Gym_Text_NateDefeat:
	.string "Oh! Ora, ora! Seu estilo de batalha é\n"
	.string "fantástico!$"

MossdeepCity_Gym_Text_NatePostBattle:
	.string "E-eu não deixo a derrota me a-abalar,\n"
	.string "por p-pior que seja.$"

MossdeepCity_Gym_Text_KathleenIntro:
	.string "Vou lhe dar um momento perfeitamente\n"
	.string "horrível e assustador!$"

MossdeepCity_Gym_Text_KathleenDefeat:
	.string "N-nãããão!$"

MossdeepCity_Gym_Text_KathleenPostBattle:
	.string "Sua vitalidade é contagiosa! Saia logo\n"
	.string "de perto de mim!$"

MossdeepCity_Gym_Text_CliffordIntro:
	.string "Posso ter passado do auge, mas não me\n"
	.string "trate com pena.$"

MossdeepCity_Gym_Text_CliffordDefeat:
	.string "Ah, você transborda a força da\n"
	.string "juventude!$"

MossdeepCity_Gym_Text_CliffordPostBattle:
	.string "Parece que não pude superar sua\n"
	.string "energia jovem.$"

MossdeepCity_Gym_Text_MaceyIntro:
	.string "Você não vai chegar ao fim! Não se eu\n"
	.string "puder evitar!$"

MossdeepCity_Gym_Text_MaceyDefeat:
	.string "Como você pode ser tão absurdamente\n"
	.string "forte?$"

MossdeepCity_Gym_Text_MaceyPostBattle:
	.string "Humpf! Você pode ser forte, mas não\n"
	.string "combina com o tipo HPÍQUICO!\p"
	.string "Seu jeito de lutar é meio brutal!$"

MossdeepCity_Gym_Text_NicholasIntro:
	.string "Wroooar! Prove meu superpoder POKéMON\n"
	.string "de batalha!$"

MossdeepCity_Gym_Text_NicholasDefeat:
	.string "Oh! Acabou comigo!$"

MossdeepCity_Gym_Text_NicholasPostBattle:
	.string "Muito bem! Agora vou criar um poder\n"
	.string "POKéMON especial e invencível.$"

MossdeepCity_Gym_Text_TateAndLizaIntro:
	.string "TATE: Hehehe… Levou um susto?\p"
	.string "LIZA: Fufufu… Levou um susto?\p"
	.string "TATE: São dois LÍDERES! LIZA: São dois\n"
	.string "LÍDERES!\p"
	.string "TATE: Somos gêmeos! LIZA: Somos\n"
	.string "gêmeos!\p"
	.string "TATE: Nem precisamos falar, porque…\n"
	.string "LIZA: Cada um sabe o que…\p"
	.string "TATE: O outro está pensando… LIZA:\n"
	.string "Tudo na nossa mente!\p"
	.string "TATE: Esta nossa combinação… LIZA:\n"
	.string "Consegue vencer?$"

MossdeepCity_Gym_Text_TateAndLizaDefeat:
	.string "TATE: O quê?! Nossa combinação… LIZA:\n"
	.string "Foi destruída!\p"
	.string "TATE: Fazer o quê. Você venceu… LIZA:\n"
	.string "Então, em reconhecimento, leve isto.$"

MossdeepCity_Gym_Text_ReceivedMindBadge:
	.string "{PLAYER} recebeu a MIND BADGE de TATE e\n"
	.string "LIZA.$"

MossdeepCity_Gym_Text_ExplainMindBadgeTakeThis:
	.string "TATE: A MIND BADGE melhora o ATQ. ESP. e\n"
	.string "a DEF. ESP. dos POKéMON.\p"
	.string "LIZA: E permite usar o golpe de HM DIVE\n"
	.string "fora de batalha.\p"
	.string "TATE: Você também deve levar isto.$"

MossdeepCity_Gym_Text_ExplainCalmMind:
	.string "TATE: O TM04 contém… LIZA: CALM MIND!\p"
	.string "TATE: Ele aumenta o ATQ. ESP. e… LIZA:\n"
	.string "Aumenta a DEF. ESP.!\p"
	.string "TATE: É um golpe perfeito… LIZA: Para\n"
	.string "POKéMON HPÍQUICOS!\p"
	.string "… … … … … …$"

MossdeepCity_Gym_Text_RegisteredTateAndLiza:
	.string "Os LÍDERES TATE e LIZA foram\n"
	.string "registrados no POKéNAV.$"

MossdeepCity_Gym_Text_TateAndLizaPostBattle:
	.string "TATE: Parece que o laço entre você e\n"
	.string "seus POKéMON é bem mais forte que o\l"
	.string "nosso, de gêmeos.\p"
	.string "LIZA: Você vai ficar ainda mais forte!\n"
	.string "Lutamos com você, então sabemos.$"

MossdeepCity_Gym_Text_TateAndLizaNeedTwoMons:
	.string "TATE: Hehehe… Levou um susto?\p"
	.string "LIZA: Por serem dois LÍDERES?\p"
	.string "TATE: Opa, você só tem um… LIZA:\n"
	.string "POKéMON que pode batalhar.\p"
	.string "TATE: Assim não dá!\p"
	.string "LIZA: Se quer nos desafiar, traga mais\n"
	.string "POKéMON.$"

MossdeepCity_Gym_Text_GymStatue:
	.string "GINÁSIO POKéMON DE MOSSDEEP CITY$"

MossdeepCity_Gym_Text_GymStatueCertified:
	.string "GINÁSIO POKéMON DE MOSSDEEP CITY\p"
	.string "TREINADORES APROVADOS POR LIZA E\n"
	.string "TATE: {PLAYER}$"

MossdeepCity_Gym_Text_TateAndLizaPreRematch:
	.string "TATE: POKéMON… LIZA: POKéMON…\p"
	.string "TATE: Mudando a mistura da equipe…\n"
	.string "LIZA: Muda o estilo de batalha.\p"
	.string "TATE: Mas eu… LIZA: Mas eu…\p"
	.string "TATE: Sempre estarei com a LIZA! LIZA:\n"
	.string "Sempre estarei com o TATE!\p"
	.string "TATE: Nossa combinação… LIZA: Vamos\n"
	.string "mostrar de novo e de novo!$"

MossdeepCity_Gym_Text_TateAndLizaRematchDefeat:
	.string "TATE: Você e seus POKéMON… LIZA:\n"
	.string "Parecem até irmãos!$"

MossdeepCity_Gym_Text_TateAndLizaPostRematch:
	.string "TATE: Você pode nos derrubar, mas\n"
	.string "sempre nos levantamos!\p"
	.string "LIZA: Porque nós dois sempre nos\n"
	.string "apoiamos!$"

MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons:
	.string "TATE: Você voltou… LIZA: Você voltou…\p"
	.string "TATE: Para uma revanche. LIZA: Para uma\n"
	.string "revanche.\p"
	.string "TATE: Mas… LIZA: Para a nossa luta…\p"
	.string "TATE: Você trouxe só um POKéMON! LIZA:\n"
	.string "Você trouxe só um POKéMON!\p"
	.string "TATE: Precisamos que traga ao menos…\n"
	.string "LIZA: Dois POKéMON quando voltar.$"
