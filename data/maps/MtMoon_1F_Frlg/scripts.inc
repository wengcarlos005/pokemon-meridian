MtMoon_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtMoon_1F_OnTransition
	.byte 0

MtMoon_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_MT_MOON_1F
	end

MtMoon_1F_EventScript_ZubatSign::
	msgbox MtMoon_1F_Text_ZubatIsABloodsucker, MSGBOX_SIGN
	end

MtMoon_1F_EventScript_Marcos::
	trainerbattle_single TRAINER_HIKER_MARCOS, MtMoon_1F_Text_MarcosIntro, MtMoon_1F_Text_MarcosDefeat
	msgbox MtMoon_1F_Text_MarcosPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Josh::
	trainerbattle_single TRAINER_YOUNGSTER_JOSH, MtMoon_1F_Text_JoshIntro, MtMoon_1F_Text_JoshDefeat
	msgbox MtMoon_1F_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Miriam::
	trainerbattle_single TRAINER_LASS_MIRIAM, MtMoon_1F_Text_MiriamIntro, MtMoon_1F_Text_MiriamDefeat
	msgbox MtMoon_1F_Text_MiriamPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Iris::
	trainerbattle_single TRAINER_LASS_IRIS, MtMoon_1F_Text_IrisIntro, MtMoon_1F_Text_IrisDefeat
	msgbox MtMoon_1F_Text_IrisPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Jovan::
	trainerbattle_single TRAINER_SUPER_NERD_JOVAN, MtMoon_1F_Text_JovanIntro, MtMoon_1F_Text_JovanDefeat
	msgbox MtMoon_1F_Text_JovanPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Kent::
	trainerbattle_single TRAINER_BUG_CATCHER_KENT, MtMoon_1F_Text_KentIntro, MtMoon_1F_Text_KentDefeat
	msgbox MtMoon_1F_Text_KentPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Robby::
	trainerbattle_single TRAINER_BUG_CATCHER_ROBBY, MtMoon_1F_Text_RobbyIntro, MtMoon_1F_Text_RobbyDefeat
	msgbox MtMoon_1F_Text_RobbyPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_Text_MarcosIntro::
	.string "OPA! Que susto! …Ah, é só uma criança!$"

MtMoon_1F_Text_MarcosDefeat::
	.string "Uau! Outro susto!$"

MtMoon_1F_Text_MarcosPostBattle::
	.string "Criança não devia andar por aqui no\n"
	.string "escuro.$"

MtMoon_1F_Text_JoshIntro::
	.string "Você também veio explorar a caverna?$"

MtMoon_1F_Text_JoshDefeat::
	.string "Perder é horrível! Que mico.$"

MtMoon_1F_Text_JoshPostBattle::
	.string "Vim até aqui só para impressionar as\n"
	.string "meninas.$"

MtMoon_1F_Text_MiriamIntro::
	.string "Uau! É bem maior aqui dentro do que eu\n"
	.string "pensava!$"

MtMoon_1F_Text_MiriamDefeat::
	.string "Ah! Perdi!$"

MtMoon_1F_Text_MiriamPostBattle::
	.string "Como se sai daqui? É tão grande que\n"
	.string "posso me perder.$"

MtMoon_1F_Text_JovanIntro::
	.string "O quê! Não chegue assim de fininho!$"

MtMoon_1F_Text_JovanDefeat::
	.string "Os meus POKéMON não deram conta!$"

MtMoon_1F_Text_JovanPostBattle::
	.string "Preciso achar POKéMON mais fortes.\n"
	.string "Onde será que estão?$"

MtMoon_1F_Text_IrisIntro::
	.string "Quê? Estou esperando os meus amigos me\n"
	.string "acharem aqui.$"

MtMoon_1F_Text_IrisDefeat::
	.string "Eu perdi?$"

MtMoon_1F_Text_IrisPostBattle::
	.string "Vim porque ouvi dizer que há fósseis\n"
	.string "muito raros aqui.$"

MtMoon_1F_Text_KentIntro::
	.string "Há homens suspeitos na caverna. E você,\n"
	.string "quem é?$"

MtMoon_1F_Text_KentDefeat::
	.string "Você me pegou!$"

MtMoon_1F_Text_KentPostBattle::
	.string "Eu vi todos! Tenho certeza de que são\n"
	.string "da EQUIPE ROCKET!$"

MtMoon_1F_Text_RobbyIntro::
	.string "É preciso atravessar esta caverna para\n"
	.string "chegar a CERULEAN CITY.$"

MtMoon_1F_Text_RobbyDefeat::
	.string "Perdi.$"

MtMoon_1F_Text_RobbyPostBattle::
	.string "ZUBAT é difícil! Mas, se você capturar\n"
	.string "um, vai poder contar com ele.$"

MtMoon_1F_Text_ZubatIsABloodsucker::
	.string "Cuidado! ZUBAT chupa sangue!$"

MtMoon_1F_Text_BrockHelpsExcavateFossils::
	.string "Oi, estou escavando fósseis aqui\n"
	.string "embaixo do MT. MOON.\p"
	.string "Às vezes, BROCK, do GINÁSIO DE PEWTER,\n"
	.string "me dá uma mão.$"
