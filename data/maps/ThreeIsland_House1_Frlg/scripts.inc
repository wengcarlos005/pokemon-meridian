ThreeIsland_House1_Frlg_MapScripts::
	.byte 0

ThreeIsland_House1_EventScript_Lostelle::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	msgbox ThreeIsland_House1_Text_YoureAlwaysSoCool
	release
	end

ThreeIsland_House1_EventScript_DisplayCase::
	msgbox ThreeIsland_House1_Text_RareRocksGemsDisplayed, MSGBOX_SIGN
	end

ThreeIsland_House1_Text_YoureAlwaysSoCool::
	.string "LOSTELLE: Oi, {PLAYER}! Você é sempre\n"
	.string "tão legal!\p"
	.string "Um dia faço almoço para você também,\n"
	.string "{PLAYER}.$"

ThreeIsland_House1_Text_RareRocksGemsDisplayed::
	.string "Pedras e gemas raras em exposição.$"

