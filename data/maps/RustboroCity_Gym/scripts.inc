RustboroCity_Gym_MapScripts::
	.byte 0

RustboroCity_Gym_EventScript_Roxanne::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneRematch
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, RustboroCity_Gym_EventScript_GiveRockTomb
	msgbox RustboroCity_Gym_Text_RoxannePostBattle, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneDefeated::
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox RustboroCity_Gym_Text_StoneBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	goto RustboroCity_Gym_EventScript_GiveRockTomb
	end

RustboroCity_Gym_EventScript_GiveRockTomb::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox RustboroCity_Gym_Text_ExplainRockTomb, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneRematch::
	trainerbattle_rematch_double TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxannePreRematch, RustboroCity_Gym_Text_RoxanneRematchDefeat, RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons
	msgbox RustboroCity_Gym_Text_RoxannePostRematch, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Josh::
	trainerbattle_single TRAINER_JOSH, RustboroCity_Gym_Text_JoshIntro, RustboroCity_Gym_Text_JoshDefeat
	msgbox RustboroCity_Gym_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Tommy::
	trainerbattle_single TRAINER_TOMMY, RustboroCity_Gym_Text_TommyIntro, RustboroCity_Gym_Text_TommyDefeat
	msgbox RustboroCity_Gym_Text_TommyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Marc::
	trainerbattle_single TRAINER_MARC, RustboroCity_Gym_Text_MarcIntro, RustboroCity_Gym_Text_MarcDefeat
	msgbox RustboroCity_Gym_Text_MarcPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, RustboroCity_Gym_EventScript_GymGuidePostVictory
	msgbox RustboroCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GymGuidePostVictory::
	msgbox RustboroCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_GymStatueCertified::
	msgbox RustboroCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_GymStatue::
	msgbox RustboroCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_RegisterRoxanne::
	lockall
	pokenavcall RustboroCity_Gym_Text_RoxanneRegisterCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Gym_Text_RegisteredRoxanne, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_ROXANNE_MATCH_CALL
	clearflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	releaseall
	end

RustboroCity_Gym_Text_GymGuideAdvice:
	.string "E aí, tudo bem?\p"
	.string "Escute, meu chapa! Quer se tornar\n"
	.string "CAMPEÃO?\p"
	.string "Eu não sou TREINADOR, mas posso dar\n"
	.string "dicas para vencer.\p"
	.string "Então está combinado! Rumo ao\n"
	.string "CAMPEONATO POKéMON juntos!\p"
	.string "Seu trabalho é juntar INSÍGNIAS,\n"
	.string "certo?\p"
	.string "Mas os LÍDERES não são moleza!\p"
	.string "É aí que eu entro! Estou aqui para dar\n"
	.string "conselhos de especialista!\p"
	.string "ROXANNE, a LÍDER, usa POKéMON de PEDRA.\p"
	.string "O tipo PEDRA é resistente, mas não\n"
	.string "aguenta golpes de ÁGUA e PLANTA.\p"
	.string "Se vencer a LÍDER, venha me ver depois.\p"
	.string "Vá com tudo!$"

RustboroCity_Gym_Text_GymGuidePostVictory:
	.string "Uou! Que vitória de tirar o fôlego! Minha\n"
	.string "torcida deve ter funcionado!\p"
	.string "Ótimo! Veja seu CARTÃO DE TREINADOR.\p"
	.string "A STONE BADGE já deve estar registrada\n"
	.string "nele.\p"
	.string "Em outras palavras…\p"
	.string "Você subiu o primeiro degrau rumo ao\n"
	.string "CAMPEONATO!\p"
	.string "Deve ser uma sensação incrível!$"

RustboroCity_Gym_Text_JoshIntro:
	.string "Não subestime os TREINADORES do\n"
	.string "GINÁSIO! Vou mostrar por que somos\l"
	.string "melhores!$"

RustboroCity_Gym_Text_JoshDefeat:
	.string "Você era demais para mim…$"

RustboroCity_Gym_Text_JoshPostBattle:
	.string "Você ainda não viu nada do poder\n"
	.string "terrível do tipo PEDRA!$"

RustboroCity_Gym_Text_TommyIntro:
	.string "Se não me vencer, não terá chance\n"
	.string "contra a ROXANNE!$"

RustboroCity_Gym_Text_TommyDefeat:
	.string "Uau! Você tem potencial!$"

RustboroCity_Gym_Text_TommyPostBattle:
	.string "A ROXANNE é várias vezes mais forte que\n"
	.string "eu.\p"
	.string "É melhor ficar esperto!$"

RustboroCity_Gym_Text_MarcIntro:
	.string "Estamos no meio da cidade, mas e daí?\p"
	.string "Meus POKéMON de PEDRA precisam de\n"
	.string "espaço para arrasar!$"

RustboroCity_Gym_Text_MarcDefeat:
	.string "Puxa vida! Que desafiante mais valente!$"

RustboroCity_Gym_Text_MarcPostBattle:
	.string "Tiro o chapéu para nossa LÍDER.\p"
	.string "Foi preciso inteligência e bom senso\n"
	.string "para escolher o tipo PEDRA tão jovem.$"

RustboroCity_Gym_Text_RoxanneIntro:
	.string "Olá, eu sou ROXANNE, LÍDER do GINÁSIO\n"
	.string "POKéMON de RUSTBORO.\p"
	.string "Virei LÍDER para aplicar nas batalhas o\n"
	.string "que aprendi na ESCOLA DE TREINADORES\l"
	.string "POKéMON.\p"
	.string "Pode me mostrar como você batalha, e\n"
	.string "com quais POKéMON?$"

RustboroCity_Gym_Text_RoxanneDefeat:
	.string "Então… eu perdi…\p"
	.string "Parece que ainda tenho muito a\n"
	.string "aprender…\p"
	.string "Entendo.\p"
	.string "As regras da LIGA POKéMON dizem que\n"
	.string "quem vence um LÍDER deve receber isto.\p"
	.string "Por favor, aceite a STONE BADGE oficial\n"
	.string "da LIGA POKéMON.$"

RustboroCity_Gym_Text_ReceivedStoneBadge:
	.string "{PLAYER} recebeu a STONE BADGE de\n"
	.string "ROXANNE.$"

RustboroCity_Gym_Text_StoneBadgeInfoTakeThis:
	.string "A STONE BADGE aumenta o ATAQUE dos\n"
	.string "seus POKéMON.\p"
	.string "Também permite usar o golpe de HM CUT\n"
	.string "fora de batalha.\p"
	.string "Por favor, leve isto também.$"

RustboroCity_Gym_Text_ExplainRockTomb:
	.string "Esse TM39 contém ROCK TOMB.\p"
	.string "Além de causar dano com pedras, ele\n"
	.string "reduz a VELOCIDADE.\p"
	.string "Ao usar um TM, o POKéMON aprende o\n"
	.string "golpe na hora.\p"
	.string "Um POKéMON só guarda quatro golpes,\n"
	.string "então pense antes de usar.$"

RustboroCity_Gym_Text_RoxannePostBattle:
	.string "Como você é tão forte, devia desafiar\n"
	.string "outros LÍDERES.\p"
	.string "Batalhando com muitos TREINADORES, vai\n"
	.string "aprender muitas coisas.$"

RustboroCity_Gym_Text_GymStatue:
	.string "GINÁSIO POKéMON DE RUSTBORO CITY$"

RustboroCity_Gym_Text_GymStatueCertified:
	.string "GINÁSIO POKéMON DE RUSTBORO CITY\p"
	.string "TREINADORES APROVADOS POR ROXANNE:\n"
	.string "{PLAYER}$"

RustboroCity_Gym_Text_RoxanneRegisterCall:
	.string "… … … … … … … … … … … Bip!\p"
	.string "ROXANNE: Ah, olá, {PLAYER}? É a ROXANNE,\n"
	.string "de RUSTBORO CITY.\p"
	.string "O BRAWLY me contou que você vem\n"
	.string "subindo numa velocidade incrível.\p"
	.string "Bem, prefiro não achar que não posso\n"
	.string "vencer você.\p"
	.string "Prometo preparar meu GINÁSIO para você\n"
	.string "nos desafiar de novo.\p"
	.string "Espero que esteja tão ansioso por isso\n"
	.string "quanto eu!\p"
	.string "… … … … … … … … … … … Clic!$"

RustboroCity_Gym_Text_RegisteredRoxanne:
	.string "A LÍDER ROXANNE foi registrada no\n"
	.string "POKéNAV.$"

RustboroCity_Gym_Text_RoxannePreRematch:
	.string "ROXANNE: Que bom ver você de novo. Sou\n"
	.string "a ROXANNE, a LÍDER daqui.\p"
	.string "Com certeza nós dois passamos por\n"
	.string "muitas batalhas desde então.\p"
	.string "Quero ver o quanto melhoramos. Vamos\n"
	.string "batalhar!$"

RustboroCity_Gym_Text_RoxanneRematchDefeat:
	.string "Grr… Perdi de novo…$"

RustboroCity_Gym_Text_RoxannePostRematch:
	.string "ROXANNE: Ainda tenho muito a aprender\n"
	.string "sobre batalhas POKéMON.\p"
	.string "Saber disso me faz amar ainda mais\n"
	.string "batalhar!$"

RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons:
	.string "ROXANNE: Que bom ver você de novo. Sou\n"
	.string "a ROXANNE, a LÍDER daqui.\p"
	.string "Com certeza nós dois passamos por\n"
	.string "muitas batalhas desde então.\p"
	.string "Quero ver o quanto melhoramos…\p"
	.string "Ah, não… Você só tem um POKéMON?\p"
	.string "Por favor, volte com pelo menos mais um.$"
