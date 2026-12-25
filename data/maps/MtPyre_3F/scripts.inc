MtPyre_3F_MapScripts::
	.byte 0

MtPyre_3F_EventScript_William::
	trainerbattle_single TRAINER_WILLIAM, MtPyre_3F_Text_WilliamIntro, MtPyre_3F_Text_WilliamDefeat
	msgbox MtPyre_3F_Text_WilliamPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Kayla::
	trainerbattle_single TRAINER_KAYLA, MtPyre_3F_Text_KaylaIntro, MtPyre_3F_Text_KaylaDefeat
	msgbox MtPyre_3F_Text_KaylaPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Gabrielle::
	trainerbattle_single TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleIntro, MtPyre_3F_Text_GabrielleDefeat, MtPyre_3F_EventScript_RegisterGabrielle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtPyre_3F_EventScript_RematchGabrielle
	msgbox MtPyre_3F_Text_GabriellePostBattle, MSGBOX_DEFAULT
	release
	end

MtPyre_3F_EventScript_RegisterGabrielle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtPyre_3F_Text_GabrielleRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_GABRIELLE_1
	release
	end

MtPyre_3F_EventScript_RematchGabrielle::
	trainerbattle_rematch TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleRematchIntro, MtPyre_3F_Text_GabrielleRematchDefeat
	msgbox MtPyre_3F_Text_GabriellePostRematch, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_Text_WilliamIntro:
	.string "A atmosfera da montanha elevou meu\n"
	.string "poder psíquico!\p"
	.string "Você, uma mera criança… sonha em\n"
	.string "vencer?$"

MtPyre_3F_Text_WilliamDefeat:
	.string "Eu me afogo em autopiedade…$"

MtPyre_3F_Text_WilliamPostBattle:
	.string "Meu poder psíquico com certeza cresceu\n"
	.string "muito, mas…$"

MtPyre_3F_Text_KaylaIntro:
	.string "Ahahahaha!\p"
	.string "Aqui não é lugar para crianças, muito\n"
	.string "menos para você!$"

MtPyre_3F_Text_KaylaDefeat:
	.string "Perdi de forma tão limpa…$"

MtPyre_3F_Text_KaylaPostBattle:
	.string "Significa que ainda preciso treinar\n"
	.string "mais…\p"
	.string "Tenho que continuar rumo ao topo…\p"
	.string "Força, eu!$"

MtPyre_3F_Text_GabrielleIntro:
	.string "Por que veio aqui?$"

MtPyre_3F_Text_GabrielleDefeat:
	.string "Foi incrível! Você é um TREINADOR muito\n"
	.string "especial.$"

MtPyre_3F_Text_GabriellePostBattle:
	.string "Os POKéMON que já não são deste mundo.\n"
	.string "Os POKéMON que estão com você agora.\p"
	.string "E os POKéMON que você ainda vai\n"
	.string "conhecer…\p"
	.string "Todos merecem o mesmo carinho.\n"
	.string "Lembre-se disso.$"

MtPyre_3F_Text_GabrielleRegister:
	.string "Eu queria ver seus POKéMON quando\n"
	.string "crescerem mais…\p"
	.string "Por favor, deixe eu ver seu POKéNAV.$"

MtPyre_3F_Text_GabrielleRematchIntro:
	.string "Ah, é você…\p"
	.string "Veio mostrar seus POKéMON crescidos?$"

MtPyre_3F_Text_GabrielleRematchDefeat:
	.string "Que incrível! Você é uma pessoa\n"
	.string "especial.$"

MtPyre_3F_Text_GabriellePostRematch:
	.string "Os POKéMON que já não são deste mundo.\n"
	.string "Os POKéMON que estão com você agora.\p"
	.string "E os POKéMON que você ainda vai\n"
	.string "conhecer…\p"
	.string "Todos merecem o mesmo carinho. Vejo que\n"
	.string "se lembrou disso.$"

