@ Oak keeps the starters of Kanto, Johto and Hoenn. See src/saga_starters.c

Saga_EventScript_ChooseStarterSet::
	textcolor NPC_TEXT_COLOR_MALE
	message Saga_Text_WhichStarterSet
	waitmessage
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_SetKanto, Saga_Text_SetJohto, Saga_Text_SetHoenn
	copyvar VAR_SAGA_STARTER_SET, VAR_RESULT
	switch VAR_RESULT
	case 1, Saga_EventScript_SetJohto
	case 2, Saga_EventScript_SetHoenn
	msgbox Saga_Text_TookKanto, MSGBOX_DEFAULT
	return

Saga_EventScript_SetJohto::
	msgbox Saga_Text_TookJohto, MSGBOX_DEFAULT
	return

Saga_EventScript_SetHoenn::
	msgbox Saga_Text_TookHoenn, MSGBOX_DEFAULT
	return

@ Talking to Oak while the balls are on the table: another region can still be picked.
Saga_EventScript_OakChangeSet::
	msgbox Saga_Text_AnotherSet, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Saga_EventScript_OakChangeSetEnd
	call Saga_EventScript_ChooseStarterSet
Saga_EventScript_OakChangeSetEnd::
	release
	end

Saga_Text_WhichStarterSet::
	.string "OAK: Tenho amigos em três regiões, e\n"
	.string "todos me mandaram POKéMON!\p"
	.string "De onde virá o seu primeiro\n"
	.string "companheiro?$"

Saga_Text_SetKanto::
	.string "KANTO$"

Saga_Text_SetJohto::
	.string "JOHTO$"

Saga_Text_SetHoenn::
	.string "HOENN$"

Saga_Text_TookKanto::
	.string "OAK: KANTO, a nossa casa! Na mesa\n"
	.string "estão BULBASAUR, SQUIRTLE e\l"
	.string "CHARMANDER.\p"
	.string "Olhe cada POKé BALL com calma.$"

Saga_Text_TookJohto::
	.string "OAK: JOHTO! Presente do meu amigo\n"
	.string "ELM. Na mesa estão CHIKORITA,\l"
	.string "TOTODILE e CYNDAQUIL.\p"
	.string "Olhe cada POKé BALL com calma.$"

Saga_Text_TookHoenn::
	.string "OAK: HOENN! O BIRCH mandou de barco.\n"
	.string "Na mesa estão TREECKO, MUDKIP e\l"
	.string "TORCHIC.\p"
	.string "Olhe cada POKé BALL com calma.$"

Saga_Text_AnotherSet::
	.string "OAK: Qual você vai escolher? As três\n"
	.string "POKé BALLS estão na mesa.\p"
	.string "Ou prefere ver os POKéMON de outra\n"
	.string "região?$"

Saga_Text_TakeGrass::
	.string "OAK: Boa escolha! {STR_VAR_1} é do\n"
	.string "tipo PLANTA e cresce com paciência.\p"
	.string "{PLAYER}, quer ficar com\n"
	.string "{STR_VAR_1}?$"

Saga_Text_TakeWater::
	.string "OAK: Boa escolha! {STR_VAR_1} é do\n"
	.string "tipo ÁGUA e aguenta firme.\p"
	.string "{PLAYER}, quer ficar com\n"
	.string "{STR_VAR_1}?$"

Saga_Text_TakeFire::
	.string "OAK: Boa escolha! {STR_VAR_1} é do\n"
	.string "tipo FOGO e tem um gênio e tanto.\p"
	.string "{PLAYER}, quer ficar com\n"
	.string "{STR_VAR_1}?$"
