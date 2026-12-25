BattleFrontier_Lounge5_MapScripts::
	.byte 0

BattleFrontier_Lounge5_EventScript_NatureGirl::
	lock
	faceplayer
	msgbox BattleFrontier_Lounge5_Text_NatureGirlGreeting, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_Lounge5_EventScript_NatureGirlNoneShown
	chooseboxmon
	waitstate
	lock
	faceplayer
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, BattleFrontier_Lounge5_EventScript_NatureGirlNoneShown
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, BattleFrontier_Lounge5_EventScript_NatureGirlEgg
	special ShowNatureGirlMessage
	waitmessage
	waitbuttonpress
	release
	end

BattleFrontier_Lounge5_EventScript_NatureGirlEgg::
	msgbox BattleFrontier_Lounge5_Text_NatureGirlEgg, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge5_EventScript_NatureGirlNoneShown::
	msgbox BattleFrontier_Lounge5_Text_NatureGirlNoneShown, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge5_EventScript_Gentleman::
	msgbox BattleFrontier_Lounge5_Text_LadyClaimsSheUnderstandsPokemon, MSGBOX_NPC
	end

BattleFrontier_Lounge5_EventScript_BlackBelt::
	msgbox BattleFrontier_Lounge5_Text_GirlSayingSomethingProfound, MSGBOX_NPC
	end

BattleFrontier_Lounge5_EventScript_LittleBoy::
	msgbox BattleFrontier_Lounge5_Text_GirlPlaysAtRedHouseALot, MSGBOX_NPC
	end

BattleFrontier_Lounge5_Text_NatureGirlGreeting::
	.string "Ehehe! Eu sei o que os POKéMON pensam!\p"
	.string "Por favor! Posso ver seu POKéMON?$"

BattleFrontier_Lounge5_Text_NatureGirlNoneShown::
	.string "Buu! Mão de vaca!$"

BattleFrontier_Lounge5_Text_NatureGirlAttackHighAttackLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de batalhar! Ele\n"
	.string "batalha até com um montão de dodóis!$"

BattleFrontier_Lounge5_Text_NatureGirlAttackHighDefenseLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de batalhar! Mas,\n"
	.string "com muitos dodóis, vai se preocupar\l"
	.string "consigo mesmo!$"

BattleFrontier_Lounge5_Text_NatureGirlAttackHighSupportLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de batalhar! Mas,\n"
	.string "com muitos dodóis, vai virar um\l"
	.string "espertinho!$"

BattleFrontier_Lounge5_Text_NatureGirlDefenseHighAttackLow::
	.string "Hmhm…\p"
	.string "Este diz que cuida de si! Mas, com\n"
	.string "muitos dodóis, vai revidar!$"

BattleFrontier_Lounge5_Text_NatureGirlDefenseHighDefenseLow::
	.string "Hmhm…\p"
	.string "Este diz que cuida de si! Diz que se\n"
	.string "preocupa consigo com dodóis ou sem\l"
	.string "dodóis!$"

BattleFrontier_Lounge5_Text_NatureGirlDefenseHighSupportLow::
	.string "Hmhm…\p"
	.string "Este diz que cuida de si! Mas, com\n"
	.string "muitos dodóis, vai virar um espertinho!$"

BattleFrontier_Lounge5_Text_NatureGirlSupportHighAttackLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de ser espertinho!\n"
	.string "Mas, com muitos dodóis, vai revidar!$"

BattleFrontier_Lounge5_Text_NatureGirlSupportHighDefenseLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de ser espertinho!\n"
	.string "Mas, com muitos dodóis, vai se preocupar\l"
	.string "consigo mesmo!$"

BattleFrontier_Lounge5_Text_NatureGirlSupportHighSupportLow::
	.string "Hmhm…\p"
	.string "Este diz que gosta de ser espertinho!\n"
	.string "Diz que é espertinho até com um montão\l"
	.string "de dodóis!$"

BattleFrontier_Lounge5_Text_NatureGirlEgg::
	.string "Que bobagem! O OVO está dormindo! Não\n"
	.string "dá para conversar com ele!$"

BattleFrontier_Lounge5_Text_LadyClaimsSheUnderstandsPokemon::
	.string "Que encanto! Aquela mocinha diz que\n"
	.string "entende os POKéMON!$"

BattleFrontier_Lounge5_Text_GirlSayingSomethingProfound::
	.string "Tenho a sensação de que a menininha\n"
	.string "está dizendo algo profundo.$"

BattleFrontier_Lounge5_Text_GirlPlaysAtRedHouseALot::
	.string "Eu sei uma coisa!\p"
	.string "Aquela menininha brinca muito na casa\n"
	.string "vermelha!$"

