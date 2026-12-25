MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "STEVEN: Uau, {PLAYER}. É incrível que\n"
	.string "soubesse onde me achar.\p"
	.string "Você, hã… pensa em mim só como um\n"
	.string "maníaco por pedras?\p"
	.string "Não, não pode ser.\p"
	.string "Lutamos lado a lado no CENTRO ESPACIAL\n"
	.string "de MOSSDEEP.\p"
	.string "Você deve ter uma boa ideia do quanto\n"
	.string "eu sou bom.\p"
	.string "Certo, {PLAYER}, se vai me desafiar para\n"
	.string "valer, espere pelo pior!$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "Você… Eu não fazia ideia de que tinha\n"
	.string "ficado tão forte…$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "STEVEN: Pensando bem, desde que nos\n"
	.string "cruzamos na GRANITE CAVE, em DEWFORD,\l"
	.string "eu tinha um pressentimento.\p"
	.string "Achava que um dia você seria CAMPEÃO.\p"
	.string "Minhas previsões costumam se realizar.\p"
	.string "E aonde você vai agora?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Fufufu, isso nem eu saberia dizer.$"

