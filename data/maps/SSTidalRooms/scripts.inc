SSTidalRooms_MapScripts::
	.byte 0

SSTidalRooms_EventScript_SnatchGiver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_SNATCH, SSTidalRooms_EventScript_ExplainSnatch
	msgbox SSTidalRooms_Text_NotSuspiciousTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_SNATCH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SNATCH
	msgbox SSTidalRooms_Text_ExplainSnatch, MSGBOX_DEFAULT
	release
	end

SSTidalRooms_EventScript_ExplainSnatch::
	msgbox SSTidalRooms_Text_ExplainSnatch, MSGBOX_DEFAULT
	release
	end

SSTidalRooms_EventScript_Bed::
	lockall
	msgbox SSTidalRooms_Text_TakeRestOnBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	call SSTidalRooms_EventScript_ProgessCruiseAfterBed
	releaseall
	end

SSTidalRooms_EventScript_Colton::
	trainerbattle_single TRAINER_COLTON, SSTidalRooms_Text_ColtonIntro, SSTidalRooms_Text_ColtonDefeat
	msgbox SSTidalRooms_Text_ColtonPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Micah::
	trainerbattle_single TRAINER_MICAH, SSTidalRooms_Text_MicahIntro, SSTidalRooms_Text_MicahDefeat
	msgbox SSTidalRooms_Text_MicahPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Thomas::
	trainerbattle_single TRAINER_THOMAS, SSTidalRooms_Text_ThomasIntro, SSTidalRooms_Text_ThomasDefeat
	msgbox SSTidalRooms_Text_ThomasPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Jed::
	trainerbattle_double TRAINER_LEA_AND_JED, SSTidalRooms_Text_JedIntro, SSTidalRooms_Text_JedDefeat, SSTidalRooms_Text_JedNotEnoughMons
	msgbox SSTidalRooms_Text_JedPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Lea::
	trainerbattle_double TRAINER_LEA_AND_JED, SSTidalRooms_Text_LeaIntro, SSTidalRooms_Text_LeaDefeat, SSTidalRooms_Text_LeaNotEnoughMons
	msgbox SSTidalRooms_Text_LeaPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Garret::
	trainerbattle_single TRAINER_GARRET, SSTidalRooms_Text_GarretIntro, SSTidalRooms_Text_GarretDefeat
	msgbox SSTidalRooms_Text_GarretPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Naomi::
	trainerbattle_single TRAINER_NAOMI, SSTidalRooms_Text_NaomiIntro, SSTidalRooms_Text_NaomiDefeat
	msgbox SSTidalRooms_Text_NaomiPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_Text_TakeRestOnBed:
	.string "Há uma cama… Vamos descansar.$"

SSTidalRooms_Text_ColtonIntro:
	.string "Navego sempre para LILYCOVE CITY.\p"
	.string "É que gosto de assistir aos CONCURSOS.$"

SSTidalRooms_Text_ColtonDefeat:
	.string "Foi uma batalha agradável!$"

SSTidalRooms_Text_ColtonPostBattle:
	.string "Fico tão animada imaginando que\n"
	.string "POKéMON vou ver no próximo CONCURSO.\l"
	.string "Que expectativa!$"

SSTidalRooms_Text_MicahIntro:
	.string "Seus amigos são fortes?$"

SSTidalRooms_Text_MicahDefeat:
	.string "Seus amigos são mesmo fortes.$"

SSTidalRooms_Text_MicahPostBattle:
	.string "Amigos não precisam ser humanos. Para\n"
	.string "mim, os POKéMON são amigos preciosos!$"

SSTidalRooms_Text_ThomasIntro:
	.string "Diga… Você bateu na porta?$"

SSTidalRooms_Text_ThomasDefeat:
	.string "Uma derrota se aceita sem pressa nem\n"
	.string "pânico.$"

SSTidalRooms_Text_ThomasPostBattle:
	.string "Nunca perder a calma é a regra de um\n"
	.string "CAVALHEIRO.$"

SSTidalRooms_Text_JedIntro:
	.string "JED: Dá um pouco de vergonha, mas…\n"
	.string "Vamos mostrar o poder do nosso amor!$"

SSTidalRooms_Text_JedDefeat:
	.string "JED: Aah…$"

SSTidalRooms_Text_JedPostBattle:
	.string "JED: É a primeira vez que o poder do\n"
	.string "nosso amor falha! Você deve ser um\l"
	.string "TREINADOR incrível!$"

SSTidalRooms_Text_JedNotEnoughMons:
	.string "JED: Só tem um POKéMON? Não é solitário\n"
	.string "demais?$"

SSTidalRooms_Text_LeaIntro:
	.string "LEA: Me sinto meio boba, mas… Vamos\n"
	.string "mostrar o poder do nosso amor!$"

SSTidalRooms_Text_LeaDefeat:
	.string "LEA: Ah, puxa!$"

SSTidalRooms_Text_LeaPostBattle:
	.string "LEA: Não acredito! O poder do nosso\n"
	.string "amor falhou… Você deve ser um\l"
	.string "TREINADOR incrível!$"

SSTidalRooms_Text_LeaNotEnoughMons:
	.string "LEA: Eu queria batalhar… Mas você nem\n"
	.string "tem dois POKéMON…$"

SSTidalRooms_Text_GarretIntro:
	.string "Ah, chegou bem na hora.\p"
	.string "É que estou entediada. Permito que me\n"
	.string "divirta.$"

SSTidalRooms_Text_GarretDefeat:
	.string "…Já basta.$"

SSTidalRooms_Text_GarretPostBattle:
	.string "Talvez eu peça ao Papai que me compre\n"
	.string "um iate. Um iate para mim e meus\l"
	.string "POKéMON!$"

SSTidalRooms_Text_NaomiIntro:
	.string "Ah, que TREINADOR mais adorável. Quer\n"
	.string "tomar chá? Ou prefere batalhar?$"

SSTidalRooms_Text_NaomiDefeat:
	.string "Entendo. Você é do tipo ativo.$"

SSTidalRooms_Text_NaomiPostBattle:
	.string "Um cruzeiro mundial num navio de luxo\n"
	.string "tem seu charme, devo dizer…\p"
	.string "Mas admito que passear por HOENN de\n"
	.string "balsa também é encantador.$"

SSTidalRooms_Text_NotSuspiciousTakeThis:
	.string "Hã… Oi! E-eu não estou agindo de forma\n"
	.string "suspeita! Hã… Pode ficar com isto! De\l"
	.string "graça!\p"
	.string "S-sério, eu não ROUBEI de ninguém!\n"
	.string "Nunca faria isso! Está limpo! Pode usar!$"

SSTidalRooms_Text_ExplainSnatch:
	.string "SNATCH rouba os efeitos benéficos de\n"
	.string "certos golpes antes que um adversário\l"
	.string "ou aliado os aproveite.$"

