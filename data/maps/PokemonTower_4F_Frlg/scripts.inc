PokemonTower_4F_Frlg_MapScripts::
	.byte 0

PokemonTower_4F_EventScript_Paula::
	trainerbattle_single TRAINER_CHANNELER_PAULA, PokemonTower_4F_Text_PaulaIntro, PokemonTower_4F_Text_PaulaDefeat
	msgbox PokemonTower_4F_Text_PaulaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_4F_EventScript_Laurel::
	trainerbattle_single TRAINER_CHANNELER_LAUREL, PokemonTower_4F_Text_LaurelIntro, PokemonTower_4F_Text_LaurelDefeat
	msgbox PokemonTower_4F_Text_LaurelPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_4F_EventScript_Jody::
	trainerbattle_single TRAINER_CHANNELER_JODY, PokemonTower_4F_Text_JodyIntro, PokemonTower_4F_Text_JodyDefeat
	msgbox PokemonTower_4F_Text_JodyPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_4F_Text_PaulaIntro::
	.string "Fantasma! Não! Kwaaah!$"

PokemonTower_4F_Text_PaulaDefeat::
	.string "Cadê o fantasma?$"

PokemonTower_4F_Text_PaulaPostBattle::
	.string "Eu devia estar sonhando…$"

PokemonTower_4F_Text_LaurelIntro::
	.string "Seja amaldiçoado comigo! Kwaaah!$"

PokemonTower_4F_Text_LaurelDefeat::
	.string "O quê!$"

PokemonTower_4F_Text_LaurelPostBattle::
	.string "Não conseguimos descobrir a identidade\n"
	.string "dos fantasmas…$"

PokemonTower_4F_Text_JodyIntro::
	.string "Huhuhu… Não me vencerás!$"

PokemonTower_4F_Text_JodyDefeat::
	.string "Hein? Quem? O quê?$"

PokemonTower_4F_Text_JodyPostBattle::
	.string "Que os POKéMON que se foram descansem\n"
	.string "em paz…$"

