AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventMattNoticing
	end

AquaHideout_B2F_EventScript_PreventMattNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_MattNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

AquaHideout_B2F_EventScript_Matt::
	trainerbattle_single TRAINER_MATT, AquaHideout_B2F_Text_MattIntro, AquaHideout_B2F_Text_MattDefeat, AquaHideout_B2F_EventScript_SubmarineEscape
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_SubmarineEscape::
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	setvar VAR_0x8009, LOCALID_AQUA_HIDEOUT_SUBMARINE
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_OurBossGotThroughHisPreparations, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	applymovement VAR_0x8009, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject VAR_0x8009
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	release
	end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_Movement_SumbarineDepartRight:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_MattIntro:
	.string "Hehehe…\p"
	.string "Já chegou até aqui? Nós subestimamos\n"
	.string "você!\p"
	.string "Mas acaba agora!\p"
	.string "Sou muito superior aos RECRUTAS que\n"
	.string "você viu.\p"
	.string "Não estou ganhando tempo. Vou\n"
	.string "pulverizar você!$"

AquaHideout_B2F_Text_MattDefeat:
	.string "Hehehe… Então eu também perdi…$"

AquaHideout_B2F_Text_OurBossGotThroughHisPreparations:
	.string "Hehehe!\p"
	.string "Enquanto eu brincava com você, nosso\n"
	.string "CHEFE terminou os preparativos!$"

AquaHideout_B2F_Text_MattPostBattle:
	.string "Hehehe!\p"
	.string "Nosso CHEFE já partiu rumo a uma\n"
	.string "caverna no fundo do mar!\p"
	.string "Se quer ir atrás dele, procure no vasto\n"
	.string "mar além de LILYCOVE.\p"
	.string "Mas será que vai achar? Hehehe!$"

AquaHideout_B2F_Text_Grunt4Intro:
	.string "Wahahah, cansei de esperar! Você me\n"
	.string "deve uma batalha!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "Cansei de esperar… Perdi e fiquei\n"
	.string "tonto…$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "CHEFE… Já basta?$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "Painéis de teleporte, o orgulho do\n"
	.string "ESCONDERIJO!\p"
	.string "Você não faz ideia de onde está, não é?\p"
	.string "Confundir, cansar e então atacar! Esse\n"
	.string "é o nosso plano!$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "O que há com você? Nem cansou!$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "Isso me lembra… Não sei onde pus a\n"
	.string "MASTER BALL.\p"
	.string "Se eu não cuidar dela, nosso CHEFE me\n"
	.string "esfola…$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "Quando entrei na EQUIPE AQUA, a\n"
	.string "primeira coisa que aprendi foi como os\l"
	.string "painéis se conectam.$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "Eu só pensava nos painéis de\n"
	.string "teleporte…$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "Preciso aprender a batalhar melhor…$"
