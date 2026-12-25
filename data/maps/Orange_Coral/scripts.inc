Orange_Coral_MapScripts::
	.byte 0

Orange_Coral_EventScript_Sign1::
	msgbox Orange_Coral_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Coral_EventScript_Sign1_Text::
	.string "MAR DE CORAL\p"
	.string "Oeste: VALENCIA - Leste: MIKAN$"

Orange_Coral_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_CORAL_T1, Orange_Coral_EventScript_T1_Intro, Orange_Coral_EventScript_T1_Lose
	msgbox Orange_Coral_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Coral_EventScript_T1_Intro::
	.string "O segredo é respirar fundo.$"

Orange_Coral_EventScript_T1_Lose::
	.string "Fiquei sem ar!$"

Orange_Coral_EventScript_T1_After::
	.string "Inspira... expira... perde... aprende.$"

Orange_Coral_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_CORAL_T2, Orange_Coral_EventScript_T2_Intro, Orange_Coral_EventScript_T2_Lose
	msgbox Orange_Coral_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Coral_EventScript_T2_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Orange_Coral_EventScript_T2_Lose::
	.string "Aguenta e sobra.$"

Orange_Coral_EventScript_T2_After::
	.string "Bebe água e não corre na descida.$"

Orange_Coral_EventScript_T3::
	trainerbattle_single TRAINER_ORANGE_CORAL_T3, Orange_Coral_EventScript_T3_Intro, Orange_Coral_EventScript_T3_Lose
	msgbox Orange_Coral_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Orange_Coral_EventScript_T3_Intro::
	.string "Esta trilha só tem gente forte.$"

Orange_Coral_EventScript_T3_Lose::
	.string "E você é uma delas.$"

Orange_Coral_EventScript_T3_After::
	.string "Depois daqui fica ainda mais difícil.$"

Orange_Coral_EventScript_Item1::
	finditem ITEM_NUGGET
	end

Orange_Coral_EventScript_Item2::
	finditem ITEM_WATER_STONE
	end

