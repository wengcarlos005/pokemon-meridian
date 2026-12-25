ThreeIsland_House5_Frlg_MapScripts::
	.byte 0

ThreeIsland_House5_EventScript_LittleGirl::
	lock
	faceplayer
	goto_if_set FLAG_RESCUED_LOSTELLE, ThreeIsland_House5_EventScript_LittleGirlLostelleFound
	msgbox ThreeIsland_House5_Text_ImNotLostelle
	release
	end

ThreeIsland_House5_EventScript_LittleGirlLostelleFound::
	msgbox ThreeIsland_House5_Text_IllGoPlayWithLostelle
	release
	end

ThreeIsland_House5_Text_ImNotLostelle::
	.string "Eu? Não sou a LOSTELLE.\p"
	.string "Acho que ela foi à BERRY FOREST.\p"
	.string "Ela colhe FRUTAS lá para fazer o almoço.$"

ThreeIsland_House5_Text_IllGoPlayWithLostelle::
	.string "Acho que hoje vou brincar com a\n"
	.string "LOSTELLE.$"

