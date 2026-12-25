ThreeIsland_House2_Frlg_MapScripts::
	.byte 0

ThreeIsland_House2_EventScript_Man::
	lock
	faceplayer
	famechecker FAMECHECKER_SABRINA, 1
	msgbox ThreeIsland_House2_Text_IAdmireSabrina
	release
	end

ThreeIsland_House2_EventScript_Rocker::
	msgbox ThreeIsland_House2_Text_CantMakeThisSpoonBend, MSGBOX_NPC
	end

ThreeIsland_House2_Text_CantMakeThisSpoonBend::
	.string "Urrrrrrrrgggghhhh… Kwaaaaah!\p"
	.string "…Não adianta! Não consigo entortar\n"
	.string "esta colher com a mente.\p"
	.string "Talvez eu não tenha poder psíquico\n"
	.string "nenhum.$"

ThreeIsland_House2_Text_IAdmireSabrina::
	.string "Conhece a LÍDER do GINÁSIO de SAFFRON\n"
	.string "CITY?\p"
	.string "Ela usa POKéMON do tipo HPÍQUICO,\n"
	.string "certo?\p"
	.string "Eu a admiro de verdade.\p"
	.string "Dizem que ela é muito calma, e linda\n"
	.string "também.$"

