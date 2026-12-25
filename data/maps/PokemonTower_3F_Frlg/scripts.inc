PokemonTower_3F_Frlg_MapScripts::
	.byte 0

PokemonTower_3F_EventScript_Patricia::
	trainerbattle_single TRAINER_CHANNELER_PATRICIA, PokemonTower_3F_Text_PatriciaIntro, PokemonTower_3F_Text_PatriciaDefeat
	msgbox PokemonTower_3F_Text_PatriciaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_EventScript_Carly::
	trainerbattle_single TRAINER_CHANNELER_CARLY, PokemonTower_3F_Text_CarlyIntro, PokemonTower_3F_Text_CarlyDefeat
	msgbox PokemonTower_3F_Text_CarlyPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_EventScript_Hope::
	trainerbattle_single TRAINER_CHANNELER_HOPE, PokemonTower_3F_Text_HopeIntro, PokemonTower_3F_Text_HopeDefeat
	msgbox PokemonTower_3F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_Text_HopeIntro::
	.string "Urrg… Auaa… Huhu… Graa…$"

PokemonTower_3F_Text_HopeDefeat::
	.string "Ufa! Estou salva!$"

PokemonTower_3F_Text_HopePostBattle::
	.string "Dá para identificar os fantasmas com o\n"
	.string "SILPH SCOPE.$"

PokemonTower_3F_Text_CarlyIntro::
	.string "Kekeke… Kwaaah!$"

PokemonTower_3F_Text_CarlyDefeat::
	.string "Hum? O que estou fazendo?$"

PokemonTower_3F_Text_CarlyPostBattle::
	.string "Desculpe! Eu estava possuída!$"

PokemonTower_3F_Text_PatriciaIntro::
	.string "Suma daqui! Espírito maligno!$"

PokemonTower_3F_Text_PatriciaDefeat::
	.string "Ufa! O espírito se foi!$"

PokemonTower_3F_Text_PatriciaPostBattle::
	.string "As outras lá em cima… Devem estar\n"
	.string "possuídas.$"

