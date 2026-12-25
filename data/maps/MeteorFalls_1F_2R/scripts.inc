MeteorFalls_1F_2R_MapScripts::
	.byte 0

MeteorFalls_1F_2R_EventScript_Nicolas::
	trainerbattle_single TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasIntro, MeteorFalls_1F_2R_Text_NicolasDefeat, MeteorFalls_1F_2R_EventScript_RegisterNicolas
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchNicolas
	msgbox MeteorFalls_1F_2R_Text_NicolasPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterNicolas::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MeteorFalls_1F_2R_Text_NicolasRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_NICOLAS_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchNicolas::
	trainerbattle_rematch TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasRematchIntro, MeteorFalls_1F_2R_Text_NicolasRematchDefeat
	msgbox MeteorFalls_1F_2R_Text_NicolasPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_John::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnIntro, MeteorFalls_1F_2R_Text_JohnDefeat, MeteorFalls_1F_2R_Text_JohnNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJohn
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJohn
	msgbox MeteorFalls_1F_2R_Text_JohnPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJohn::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJohn::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnRematchIntro, MeteorFalls_1F_2R_Text_JohnRematchDefeat, MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JohnPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_Jay::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayIntro, MeteorFalls_1F_2R_Text_JayDefeat, MeteorFalls_1F_2R_Text_JayNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJay
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJay
	msgbox MeteorFalls_1F_2R_Text_JayPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJay::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT  @ John speaks for both during register
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJay::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayRematchIntro, MeteorFalls_1F_2R_Text_JayRematchDefeat, MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JayPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_Text_NicolasIntro:
	.string "É aqui que nós, usuários de DRAGÕES,\n"
	.string "treinamos.\p"
	.string "Até o CAMPEÃO vem. Agora vê como este\n"
	.string "lugar é especial?$"

MeteorFalls_1F_2R_Text_NicolasDefeat:
	.string "Urgh! Não esperava tanta força!$"

MeteorFalls_1F_2R_Text_NicolasPostBattle:
	.string "O caminho à frente ainda é longo e duro.\p"
	.string "Quando meus POKéMON e eu seremos os\n"
	.string "melhores?$"

MeteorFalls_1F_2R_Text_NicolasRegister:
	.string "Quero saber mais do seu poder. Vou\n"
	.string "registrar você no meu POKéNAV.$"

MeteorFalls_1F_2R_Text_NicolasRematchIntro:
	.string "Desde que nos conhecemos, treinamos\n"
	.string "duro para ser o número um.\p"
	.string "Ajude a gente a ver o quanto ficamos\n"
	.string "mais fortes!$"

MeteorFalls_1F_2R_Text_NicolasRematchDefeat:
	.string "Urgh! Não esperava tanta força!$"

MeteorFalls_1F_2R_Text_NicolasPostRematch:
	.string "É óbvio que você continuou treinando.\p"
	.string "Enquanto você for forte, eu também\n"
	.string "posso ficar mais forte!$"

MeteorFalls_1F_2R_Text_JohnIntro:
	.string "JOHN: Sempre batalhamos em dupla.\n"
	.string "Confiamos em nós mesmos.$"

MeteorFalls_1F_2R_Text_JohnDefeat:
	.string "JOHN: Ah, minha nossa. Perdemos, minha\n"
	.string "querida.$"

MeteorFalls_1F_2R_Text_JohnPostBattle:
	.string "JOHN: Estamos casados há cinquenta\n"
	.string "anos.\p"
	.string "Pensando bem, nunca venci minha\n"
	.string "querida esposa numa batalha.$"

MeteorFalls_1F_2R_Text_JohnNotEnoughMons:
	.string "JOHN: Ora, ora, que TREINADOR jovem!\p"
	.string "Batalha conosco? Se sim, volte com mais\n"
	.string "POKéMON.$"

MeteorFalls_1F_2R_Text_JohnRegister:
	.string "JOHN: Jovem TREINADOR, se houver\n"
	.string "chance, batalha conosco de novo?$"

MeteorFalls_1F_2R_Text_JayIntro:
	.string "JAY: Estamos casados há cinquenta\n"
	.string "anos.\p"
	.string "Nosso laço de casal nunca poderia se\n"
	.string "romper.$"

MeteorFalls_1F_2R_Text_JayDefeat:
	.string "JAY: Ah, puxa. Perdemos, meu querido.$"

MeteorFalls_1F_2R_Text_JayPostBattle:
	.string "JAY: Cinquenta anos de casamento…\p"
	.string "Quando brigávamos, resolvíamos tudo\n"
	.string "numa batalha POKéMON…$"

MeteorFalls_1F_2R_Text_JayNotEnoughMons:
	.string "JAY: Ora, ora, que TREINADOR jovem, não\n"
	.string "é?\p"
	.string "Se quiser batalhar conosco, volte com\n"
	.string "mais POKéMON.$"

MeteorFalls_1F_2R_Text_JohnRematchIntro:
	.string "JOHN: Sempre batalhamos em dupla.\n"
	.string "Confiamos em nós mesmos.$"

MeteorFalls_1F_2R_Text_JohnRematchDefeat:
	.string "JOHN: Ah, minha nossa. Perdemos, minha\n"
	.string "querida.$"

MeteorFalls_1F_2R_Text_JohnPostRematch:
	.string "JOHN: Cinquenta anos de casamento…\p"
	.string "Pensando bem, minha esposa e eu\n"
	.string "batalhamos dia após dia…$"

MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons:
	.string "JOHN: Ora, ora, que TREINADOR jovem!\p"
	.string "Batalha conosco? Se sim, volte com mais\n"
	.string "POKéMON.$"

MeteorFalls_1F_2R_Text_JayRematchIntro:
	.string "JAY: Estamos casados há cinquenta\n"
	.string "anos.\p"
	.string "Sempre nos apoiamos. Foi assim que\n"
	.string "ficamos fortes.$"

MeteorFalls_1F_2R_Text_JayRematchDefeat:
	.string "JAY: Ah, puxa. Perdemos, meu querido.$"

MeteorFalls_1F_2R_Text_JayPostRematch:
	.string "JAY: Cinquenta anos de casamento…\n"
	.string "Aconteceu tanta coisa.\p"
	.string "Espero que continuemos criando boas\n"
	.string "lembranças juntos.$"

MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons:
	.string "JAY: Ora, ora, que TREINADOR jovem, não\n"
	.string "é?\p"
	.string "Se quiser batalhar conosco, volte com\n"
	.string "mais POKéMON.$"

