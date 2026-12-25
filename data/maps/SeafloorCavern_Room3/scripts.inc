SeafloorCavern_Room3_MapScripts::
	.byte 0

SeafloorCavern_Room3_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_Text_ShellyIntro, SeafloorCavern_Room3_Text_ShellyDefeat
	msgbox SeafloorCavern_Room3_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, SeafloorCavern_Room3_Text_Grunt5Intro, SeafloorCavern_Room3_Text_Grunt5Defeat
	msgbox SeafloorCavern_Room3_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_Text_ShellyIntro:
	.string "Ahahahaha!\p"
	.string "Como conseguiu chegar aqui sem\n"
	.string "submarino? Que criança impressionante!\p"
	.string "Mas… Não posso deixar você se meter por\n"
	.string "aqui.\p"
	.string "E quero vingança pelo que houve no\n"
	.string "INSTITUTO DO TEMPO…\p"
	.string "Vou lhe dar um gostinho de dor!\n"
	.string "Conforme-se!$"

SeafloorCavern_Room3_Text_ShellyDefeat:
	.string "Ahahahaha!\p"
	.string "Ai!$"

SeafloorCavern_Room3_Text_ShellyPostBattle:
	.string "Ahahahaha! Você é forte demais.\p"
	.string "É uma pena enorme você não ser da\n"
	.string "EQUIPE AQUA.\p"
	.string "Poderia aproveitar conosco o mundo\n"
	.string "fabuloso que nosso CHEFE prometeu…$"

SeafloorCavern_Room3_Text_Grunt5Intro:
	.string "Para realizar nosso sonho, precisamos\n"
	.string "do poder dos POKéMON.\p"
	.string "Mas intrometidos como você usam esse\n"
	.string "poder para nos atrapalhar até num lugar\l"
	.string "destes!\p"
	.string "A vida simplesmente não anda como a\n"
	.string "gente quer!$"

SeafloorCavern_Room3_Text_Grunt5Defeat:
	.string "Gwah!$"

SeafloorCavern_Room3_Text_Grunt5PostBattle:
	.string "Sabe, nós não ousamos questionar nosso\n"
	.string "líder.\p"
	.string "E aí vem você, um simples pivete,\n"
	.string "enfrentar nosso CHEFE.\p"
	.string "Talvez… você seja mesmo especial…$"

