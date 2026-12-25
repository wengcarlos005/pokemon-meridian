Alola_Malie_Aether_MapScripts::
	.byte 0

Alola_Malie_Aether_EventScript_G1::
	trainerbattle_single TRAINER_ALOLA_AETHER_G1, Alola_Malie_Aether_EventScript_G1_Intro, Alola_Malie_Aether_EventScript_G1_Lose
	msgbox Alola_Malie_Aether_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Alola_Malie_Aether_EventScript_G1_Intro::
	.string "FABA: Sem hora marcada, ninguém fala\n"
	.string "com a presidente!$"

Alola_Malie_Aether_EventScript_G1_Lose::
	.string "FABA: O elevador fica à direita. Eu\n"
	.string "coopero! Eu coopero!$"

Alola_Malie_Aether_EventScript_G1_After::
	.string "FABA: O NULO foi ideia minha. Eu devia\n"
	.string "estar orgulhoso... devia.$"

Alola_Malie_Aether_EventScript_G2::
	trainerbattle_single TRAINER_ALOLA_AETHER_G2, Alola_Malie_Aether_EventScript_G2_Intro, Alola_Malie_Aether_EventScript_G2_Lose
	msgbox Alola_Malie_Aether_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Alola_Malie_Aether_EventScript_G2_Intro::
	.string "GUZMA: É o GUZMA de novo! Ela disse que\n"
	.string "eu tenho talento. ELA disse!$"

Alola_Malie_Aether_EventScript_G2_Lose::
	.string "GUZMA: GUZMA, qual é o seu problema?!$"

Alola_Malie_Aether_EventScript_G2_After::
	.string "GUZMA: Ela nem olhou para mim quando eu\n"
	.string "perdi.$"

Alola_Malie_Aether_EventScript_Boss::
	lock
	faceplayer
	msgbox Alola_Malie_Aether_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ALOLA_TALE_AETHER, Alola_Malie_Aether_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_ALOLA_TALE_AETHER, Alola_Malie_Aether_EventScript_Boss_F1_Lose
Alola_Malie_Aether_EventScript_Boss_F1::
	msgbox Alola_Malie_Aether_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	removeobject 2
	setflag FLAG_ALOLA_TALE_AETHER
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Malie_Aether_EventScript_Boss_Text::
	.string "LUSAMINE: Os meus filhos me deixaram.\n"
	.string "Os dois. Coisas feias, ingratas.\p"
	.string "Mas elas, as minhas criaturas, são\n"
	.string "perfeitas! E o pequeno COSMOG vai abrir\l"
	.string "a porta para mim!\p"
	.string "Você está estragando a minha sala!$"

Alola_Malie_Aether_EventScript_Boss_F1_Lose::
	.string "LUSAMINE: Que feio! Que coisa mais\n"
	.string "FEIA!$"

Alola_Malie_Aether_EventScript_Boss_After::
	.string "O NEBBY grita. O céu se abre em toda a\n"
	.string "ALOLA!\p"
	.string "LUSAMINE sorri, segura a mão do GUZMA e\n"
	.string "salta para dentro do buraco.\p"
	.string "LILLIE: Mãe...!\p"
	.string "LILLIE: O NEBBY virou um casulo e não se\n"
	.string "mexe. Eu não vou mais ter medo. Vou com\l"
	.string "você até o ALTAR, em PONI!$"

