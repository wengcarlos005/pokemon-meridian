RockTunnel_B1F_Frlg_MapScripts::
	.byte 0

RockTunnel_B1F_EventScript_Sofia::
	trainerbattle_single TRAINER_PICNICKER_SOFIA, RockTunnel_B1F_Text_SofiaIntro, RockTunnel_B1F_Text_SofiaDefeat
	msgbox RockTunnel_B1F_Text_SofiaPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Martha::
	trainerbattle_single TRAINER_PICNICKER_MARTHA, RockTunnel_B1F_Text_MarthaIntro, RockTunnel_B1F_Text_MarthaDefeat
	msgbox RockTunnel_B1F_Text_MarthaPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Dudley::
	trainerbattle_single TRAINER_HIKER_DUDLEY, RockTunnel_B1F_Text_DudleyIntro, RockTunnel_B1F_Text_DudleyDefeat
	msgbox RockTunnel_B1F_Text_DudleyPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Allen::
	trainerbattle_single TRAINER_HIKER_ALLEN, RockTunnel_B1F_Text_AllenIntro, RockTunnel_B1F_Text_AllenDefeat
	msgbox RockTunnel_B1F_Text_AllenPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Eric::
	trainerbattle_single TRAINER_HIKER_ERIC, RockTunnel_B1F_Text_EricIntro, RockTunnel_B1F_Text_EricDefeat
	msgbox RockTunnel_B1F_Text_EricPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Cooper::
	trainerbattle_single TRAINER_POKEMANIAC_COOPER, RockTunnel_B1F_Text_CooperIntro, RockTunnel_B1F_Text_CooperDefeat
	msgbox RockTunnel_B1F_Text_CooperPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Steve::
	trainerbattle_single TRAINER_POKEMANIAC_STEVE, RockTunnel_B1F_Text_SteveIntro, RockTunnel_B1F_Text_SteveDefeat
	msgbox RockTunnel_B1F_Text_StevePostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_EventScript_Winston::
	trainerbattle_single TRAINER_POKEMANIAC_WINSTON, RockTunnel_B1F_Text_WinstonIntro, RockTunnel_B1F_Text_WinstonDefeat
	msgbox RockTunnel_B1F_Text_WinstonPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_B1F_Text_SofiaIntro::
	.string "Sabe como não se perder nas montanhas?\p"
	.string "Entorte galhos para marcar o caminho.$"

RockTunnel_B1F_Text_SofiaDefeat::
	.string "Ahhh! Fiz o que pude!$"

RockTunnel_B1F_Text_SofiaPostBattle::
	.string "Quero ir para casa!$"

RockTunnel_B1F_Text_DudleyIntro::
	.string "Hahaha! Consegue vencer minha força?$"

RockTunnel_B1F_Text_DudleyDefeat::
	.string "Ops! Faltou músculo!$"

RockTunnel_B1F_Text_DudleyPostBattle::
	.string "Uso a força porque odeio pensar.$"

RockTunnel_B1F_Text_CooperIntro::
	.string "Você tem uma POKéDEX? Eu também quero.$"

RockTunnel_B1F_Text_CooperDefeat::
	.string "Poxa! Que inveja!$"

RockTunnel_B1F_Text_CooperPostBattle::
	.string "Quando completar a POKéDEX, me dá ela?$"

RockTunnel_B1F_Text_SteveIntro::
	.string "Hã… Você conhece cosplay de POKéMON?$"

RockTunnel_B1F_Text_SteveDefeat::
	.string "Bom, é isso.$"

RockTunnel_B1F_Text_StevePostBattle::
	.string "Cosplay de POKéMON é se fantasiar de\n"
	.string "POKéMON por diversão.\p"
	.string "CLEFAIRY é o favorito.$"

RockTunnel_B1F_Text_AllenIntro::
	.string "Minhas técnicas POKéMON vão fazer você\n"
	.string "chorar!$"

RockTunnel_B1F_Text_AllenDefeat::
	.string "Desisto! Sua técnica é melhor!$"

RockTunnel_B1F_Text_AllenPostBattle::
	.string "Nas montanhas há muitos POKéMON do\n"
	.string "tipo PEDRA.$"

RockTunnel_B1F_Text_MarthaIntro::
	.string "Não venho muito aqui, mas vou batalhar\n"
	.string "com você.$"

RockTunnel_B1F_Text_MarthaDefeat::
	.string "Ah! Perdi!$"

RockTunnel_B1F_Text_MarthaPostBattle::
	.string "Gosto de POKéMON pequeninos. Os\n"
	.string "grandes dão medo!$"

RockTunnel_B1F_Text_EricIntro::
	.string "Mande o seu melhor ataque!$"

RockTunnel_B1F_Text_EricDefeat::
	.string "Fui atingido!$"

RockTunnel_B1F_Text_EricPostBattle::
	.string "Vou criar meus POKéMON para vencer os\n"
	.string "seus.$"

RockTunnel_B1F_Text_WinstonIntro::
	.string "Em casa, eu desenho POKéMON.$"

RockTunnel_B1F_Text_WinstonDefeat::
	.string "Ufa… Estou exausto…$"

RockTunnel_B1F_Text_WinstonPostBattle::
	.string "Sou artista, não lutador. Vou para casa\n"
	.string "desenhar.$"

