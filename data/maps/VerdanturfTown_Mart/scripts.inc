VerdanturfTown_Mart_MapScripts::
	.byte 0

VerdanturfTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VerdanturfTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
VerdanturfTown_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_FLUFFY_TAIL
	pokemartlistend

VerdanturfTown_Mart_EventScript_Boy::
	msgbox VerdanturfTown_Mart_Text_XSpecialIsCrucial, MSGBOX_NPC
	end

VerdanturfTown_Mart_EventScript_ExpertF::
	msgbox VerdanturfTown_Mart_Text_NoStrategyGuidesForBattleTent, MSGBOX_NPC
	end

VerdanturfTown_Mart_EventScript_Lass::
	msgbox VerdanturfTown_Mart_Text_NestBallOnWeakenedPokemon, MSGBOX_NPC
	end

VerdanturfTown_Mart_Text_XSpecialIsCrucial:
	.string "Em qualquer batalha POKéMON, X SPECIAL\n"
	.string "é essencial.\p"
	.string "Aumenta o poder de alguns golpes, mesmo\n"
	.string "que só por uma batalha.$"

VerdanturfTown_Mart_Text_NoStrategyGuidesForBattleTent:
	.string "Parece que não vendem guias de\n"
	.string "estratégia para a TENDA DE BATALHA…\p"
	.string "Pelo jeito, só dá para contar com a\n"
	.string "própria cabeça…$"

VerdanturfTown_Mart_Text_NestBallOnWeakenedPokemon:
	.string "A NEST BALL funciona melhor em POKéMON\n"
	.string "mais fracos.\p"
	.string "VERDANTURF é o único lugar que vende.$"

