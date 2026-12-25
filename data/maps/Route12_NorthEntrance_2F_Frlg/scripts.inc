Route12_NorthEntrance_2F_Frlg_MapScripts::
	.byte 0

Route12_NorthEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route12_NorthEntrance_2F_Text_TheresManFishing, MSGBOX_SIGN
	end

Route12_NorthEntrance_2F_EventScript_RightBinoculars::
	msgbox Route12_NorthEntrance_2F_Text_ItsPokemonTower, MSGBOX_SIGN
	end

Route12_NorthEntrance_2F_EventScript_Lass::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM27, Route12_NorthEntrance_2F_EventScript_ExplainTM27
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Route12_NorthEntrance_2F_EventScript_TakeTMMale
	call_if_eq VAR_RESULT, FEMALE, Route12_NorthEntrance_2F_EventScript_TakeTMFemale
	checkitemspace ITEM_TM27
	goto_if_eq VAR_RESULT, FALSE, Route12_NorthEntrance_2F_EventScript_NoRoomForTM27
	giveitem_msg Route12_NorthEntrance_2F_Text_ReceivedTM27FromLittleGirl, ITEM_TM27
	msgbox Route12_NorthEntrance_2F_Text_ExplainTM27
	setflag FLAG_GOT_TM27
	release
	end

Route12_NorthEntrance_2F_EventScript_TakeTMMale::
	msgbox Route12_NorthEntrance_2F_Text_TakeTMDontNeedAnymoreMale
	return

Route12_NorthEntrance_2F_EventScript_TakeTMFemale::
	msgbox Route12_NorthEntrance_2F_Text_TakeTMDontNeedAnymoreFemale
	return

Route12_NorthEntrance_2F_EventScript_NoRoomForTM27::
	msgbox Route12_NorthEntrance_2F_Text_DontHaveRoomForThis
	release
	end

Route12_NorthEntrance_2F_EventScript_ExplainTM27::
	msgbox Route12_NorthEntrance_2F_Text_ExplainTM27
	release
	end

@ Male and female text identical, differ (presumably) in JP
Route12_NorthEntrance_2F_Text_TakeTMDontNeedAnymoreMale::
	.string "As cinzas do meu POKéMON estão na\n"
	.string "TORRE POKéMON.\p"
	.string "Pode ficar com este TM. Não preciso mais\n"
	.string "dele…$"

Route12_NorthEntrance_2F_Text_TakeTMDontNeedAnymoreFemale::
	.string "As cinzas do meu POKéMON estão na\n"
	.string "TORRE POKéMON.\p"
	.string "Pode ficar com este TM. Não preciso mais\n"
	.string "dele…$"

Route12_NorthEntrance_2F_Text_ReceivedTM27FromLittleGirl::
	.string "{PLAYER} recebeu o TM27 da garotinha.$"

Route12_NorthEntrance_2F_Text_ExplainTM27::
	.string "O TM27 é um golpe chamado RETURN…\p"
	.string "Se você cuidar bem do seu POKéMON, ele\n"
	.string "retribui o seu amor lutando com toda a\l"
	.string "força.$"

Route12_NorthEntrance_2F_Text_DontHaveRoomForThis::
	.string "Você não tem espaço para isto.$"

Route12_NorthEntrance_2F_Text_TheresManFishing::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "Tem um homem pescando!$"

Route12_NorthEntrance_2F_Text_ItsPokemonTower::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "É a TORRE POKéMON!$"

