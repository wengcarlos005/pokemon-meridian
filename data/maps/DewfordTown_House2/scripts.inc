DewfordTown_House2_MapScripts::
	.byte 0

DewfordTown_House2_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SILK_SCARF, DewfordTown_House2_EventScript_ExplainSilkScarf
	msgbox DewfordTown_House2_Text_WantYouToHaveSilkScarf, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_House2_EventScript_NoRoomForScarf
	setflag FLAG_RECEIVED_SILK_SCARF
	release
	end

DewfordTown_House2_EventScript_NoRoomForScarf::
	msgbox DewfordTown_House2_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_ExplainSilkScarf::
	msgbox DewfordTown_House2_Text_ExplainSilkScarf, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_Boy::
	msgbox DewfordTown_House2_Text_BrawlySoCool, MSGBOX_NPC
	end

DewfordTown_House2_Text_WantYouToHaveSilkScarf:
	.string "Encha os olhos com isto!\p"
	.string "É um SILK SCARF. É o que há de mais\n"
	.string "moderno na moda!\p"
	.string "Ah, vejo seus olhos brilhando! Você\n"
	.string "aprecia meu estilo deslumbrante!\p"
	.string "Que amor de pessoa! Tome. Quero que\n"
	.string "fique com ele!$"

DewfordTown_House2_Text_NoRoom:
	.string "Ah, não tem espaço?\p"
	.string "Escute bem, este LENÇO é indispensável!\n"
	.string "Eu venderia todos os meus itens para\l"
	.string "ter um!$"

DewfordTown_House2_Text_ExplainSilkScarf:
	.string "O SILK SCARF aumenta o poder dos\n"
	.string "golpes do tipo NORMAL.\p"
	.string "É um LENÇO maravilhoso, que combina com\n"
	.string "quase todo POKéMON!$"

DewfordTown_House2_Text_BrawlySoCool:
	.string "Uau, você atravessou o mar para visitar\n"
	.string "DEWFORD?\p"
	.string "Será que veio por causa do BRAWLY?\p"
	.string "Ele é tão legal… Todo mundo o idolatra.$"

