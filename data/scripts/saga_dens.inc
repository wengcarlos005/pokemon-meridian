@ Dens of Galar and the ways to battle. See src/saga_dens.c and src/saga_trainer_style.c

Saga_EventScript_Den0::
	setvar VAR_0x8004, 0
	goto Saga_EventScript_Den
Saga_EventScript_Den1::
	setvar VAR_0x8004, 1
	goto Saga_EventScript_Den
Saga_EventScript_Den2::
	setvar VAR_0x8004, 2
	goto Saga_EventScript_Den
Saga_EventScript_Den3::
	setvar VAR_0x8004, 3
Saga_EventScript_Den::
	lock
	callnative Saga_LookIntoDen
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_DenEmpty
	bufferspeciesname STR_VAR_1, VAR_0x8005
	msgbox Saga_Text_Den, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Saga_EventScript_DenEnd
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8009, 0
	copyvar VAR_0x8008, VAR_0x8004
	copyvar VAR_0x8009, VAR_0x8005
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x8009
	playmoncry VAR_0x8005, CRY_MODE_ROAR_1
	waitmoncry
	callnative Saga_MakeDenMon
	dowildbattle
	clearflag FLAG_SAGA_DEN_BATTLE
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Saga_EventScript_DenWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Saga_EventScript_DenWon
	msgbox Saga_Text_DenStill, MSGBOX_DEFAULT
	goto Saga_EventScript_DenEnd

Saga_EventScript_DenWon::
	callnative Saga_CloseDen
	msgbox Saga_Text_DenWon, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_XL, 2
	giveitem ITEM_DYNAMAX_CANDY, 3
	random 4
	goto_if_ne VAR_RESULT, 0, Saga_EventScript_DenEnd
	giveitem ITEM_MAX_MUSHROOMS
Saga_EventScript_DenEnd::
	closemessage
	release
	end

Saga_EventScript_DenEmpty::
	msgbox Saga_Text_DenEmpty, MSGBOX_DEFAULT
	goto Saga_EventScript_DenEnd

Saga_EventScript_BattleStyle::
	message Saga_Text_StyleAsk
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Saga_Text_StyleClassic, Saga_Text_StyleDouble
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Saga_EventScript_Close
	playse SE_PIN
	goto_if_eq VAR_RESULT, 1, Saga_EventScript_StyleDouble
	clearflag FLAG_SAGA_DOUBLE_MODE
	msgbox Saga_Text_StyleClassicSet, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

Saga_EventScript_StyleDouble::
	setflag FLAG_SAGA_DOUBLE_MODE
	msgbox Saga_Text_StyleDoubleSet, MSGBOX_DEFAULT
	goto Saga_EventScript_Close

@ Professors hand over what the battles of their region need, if the player came without it.
Saga_EventScript_GearDynamax::
	goto_if_set FLAG_SAGA_GOT_DYNAMAX_BAND, Common_EventScript_NopReturn
	msgbox Saga_Text_GearDynamax, MSGBOX_DEFAULT
	giveitem ITEM_DYNAMAX_BAND
	setflag FLAG_SAGA_GOT_DYNAMAX_BAND
	return

Saga_EventScript_GearZ::
	goto_if_set FLAG_SAGA_GOT_Z_RING, Common_EventScript_NopReturn
	msgbox Saga_Text_GearZ, MSGBOX_DEFAULT
	giveitem ITEM_Z_POWER_RING
	giveitem ITEM_NORMALIUM_Z
	setflag FLAG_SAGA_GOT_Z_RING
	return

Saga_EventScript_GearTera::
	goto_if_set FLAG_SAGA_GOT_TERA_ORB, Common_EventScript_NopReturn
	msgbox Saga_Text_GearTera, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	setflag FLAG_SAGA_GOT_TERA_ORB
	setflag FLAG_SAGA_TERA_ORB_CHARGED
	return

@ Mt. Pyre: once the champion of Hoenn proved worthy, the keepers trust them with the two ORBS.
Saga_EventScript_PyreOrbs::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_set FLAG_SAGA_GOT_ORBS, Common_EventScript_NopReturn
	msgbox Saga_Text_PyreOrbs, MSGBOX_DEFAULT
	giveitem ITEM_RED_ORB
	giveitem ITEM_BLUE_ORB
	setflag FLAG_SAGA_GOT_ORBS
	msgbox Saga_Text_PyreOrbsAfter, MSGBOX_DEFAULT
	return

Saga_Text_Den::
	.string "Uma luz vermelha sobe da toca, e o\n"
	.string "chão treme!\p"
	.string "{STR_VAR_1} GIGANTAMAX está lá\n"
	.string "dentro! Quer entrar?$"

Saga_Text_DenStill::
	.string "A luz da toca continua acesa. Dá para\n"
	.string "tentar de novo!$"

Saga_Text_DenWon::
	.string "A toca se acalmou, e o chão ficou\n"
	.string "cheio de doces!$"

Saga_Text_DenEmpty::
	.string "A toca está fria. Amanhã deve ter\n"
	.string "outro POKéMON aqui.$"

Saga_Text_OptBattles::
	.string "Batalhas$"

Saga_Text_StyleAsk::
	.string "Como você quer enfrentar os\n"
	.string "TREINADORES?$"

Saga_Text_StyleClassic::
	.string "Clássico$"

Saga_Text_StyleDouble::
	.string "Em dupla$"

Saga_Text_StyleClassicSet::
	.string "Um contra um! Só alguns TREINADORES\n"
	.string "vão lutar em dupla.$"

Saga_Text_StyleDoubleSet::
	.string "Dois contra dois! Quem tiver dois\n"
	.string "POKéMON ou mais lutará em dupla.$"

Saga_Text_GearDynamax::
	.string "Você ainda não tem uma FAIXA\n"
	.string "DYNAMAX? Aqui ela é essencial!$"

Saga_Text_GearZ::
	.string "Você ainda não tem um ANEL Z? Em\n"
	.string "ALOLA ninguém fica sem um!$"

Saga_Text_GearTera::
	.string "Você ainda não tem um ORBE TERA?\n"
	.string "Leve este, já está carregado!$"

Saga_Text_PyreOrbs::
	.string "CAMPEÃO de HOENN… Os ORBES brilham\n"
	.string "quando você se aproxima.\p"
	.string "Eles escolheram você. Leve o ORBE\n"
	.string "VERMELHO e o ORBE AZUL.$"

Saga_Text_PyreOrbsAfter::
	.string "Nas mãos de GROUDON e de KYOGRE,\n"
	.string "eles acordam a REVERSÃO PRIMITIVA.\p"
	.string "Quando o sol ou a chuva não derem\n"
	.string "trégua em HOENN, siga o clima.$"
