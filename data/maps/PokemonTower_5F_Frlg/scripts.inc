PokemonTower_5F_Frlg_MapScripts::
	.byte 0

PokemonTower_5F_EventScript_Channeler::
	msgbox PokemonTower_5F_Text_RestHereInPurifiedSpace, MSGBOX_NPC
	end

PokemonTower_5F_EventScript_PurifiedZone::
	lockall
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox PokemonTower_5F_Text_PurifiedZoneMonsFullyHealed
	setvar VAR_TEMP_1, 1
	releaseall
	end

PokemonTower_5F_EventScript_ExitPurifiedZone::
	lockall
	setvar VAR_TEMP_1, 0
	releaseall
	end

PokemonTower_5F_EventScript_Tammy::
	trainerbattle_single TRAINER_CHANNELER_TAMMY, PokemonTower_5F_Text_TammyIntro, PokemonTower_5F_Text_TammyDefeat
	msgbox PokemonTower_5F_Text_TammyPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_5F_EventScript_Ruth::
	trainerbattle_single TRAINER_CHANNELER_RUTH, PokemonTower_5F_Text_RuthIntro, PokemonTower_5F_Text_RuthDefeat
	msgbox PokemonTower_5F_Text_RuthPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_5F_EventScript_Karina::
	trainerbattle_single TRAINER_CHANNELER_KARINA, PokemonTower_5F_Text_KarinaIntro, PokemonTower_5F_Text_KarinaDefeat
	msgbox PokemonTower_5F_Text_KarinaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_5F_EventScript_Janae::
	trainerbattle_single TRAINER_CHANNELER_JANAE, PokemonTower_5F_Text_JanaeIntro, PokemonTower_5F_Text_JanaeDefeat
	msgbox PokemonTower_5F_Text_JanaePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_5F_Text_RestHereInPurifiedSpace::
	.string "Venha, criança! Purifiquei este lugar.\n"
	.string "Pode descansar aqui.$"

PokemonTower_5F_Text_TammyIntro::
	.string "Me… dê… tudo… de… si…$"

PokemonTower_5F_Text_TammyDefeat::
	.string "Ah!$"

PokemonTower_5F_Text_TammyPostBattle::
	.string "Eu estava possuída.$"

PokemonTower_5F_Text_RuthIntro::
	.string "Você… vai… se unir… a nós…$"

PokemonTower_5F_Text_RuthDefeat::
	.string "Que pesadelo!$"

PokemonTower_5F_Text_RuthPostBattle::
	.string "Eu estava possuída.$"

PokemonTower_5F_Text_KarinaIntro::
	.string "Zumbis!$"

PokemonTower_5F_Text_KarinaDefeat::
	.string "Hã?$"

PokemonTower_5F_Text_KarinaPostBattle::
	.string "Recobrei os sentidos.$"

PokemonTower_5F_Text_JanaeIntro::
	.string "Urgah… Urff…$"

PokemonTower_5F_Text_JanaeDefeat::
	.string "Uuh!$"

PokemonTower_5F_Text_JanaePostBattle::
	.string "Caí diante de espíritos malignos,\n"
	.string "apesar do treino nas montanhas…$"

PokemonTower_5F_Text_PurifiedZoneMonsFullyHealed::
	.string "{PLAYER} entrou na zona purificada.\p"
	.string "Os POKéMON de {PLAYER} recuperaram\n"
	.string "todas as forças.$"

