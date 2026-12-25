#!/usr/bin/env python3
"""Short missions of Kanto, Johto and Hoenn: somebody in a Pokemon Center wants to see or to have something and pays with a rare Pokemon or item.
Also the Pokemon of Ruby and Sapphire that Emerald left out of the wild. Run after johto.py and regions.py; running it again changes nothing.
The order of QUESTS gives the numbers of the flags, which are in saves: only append. (The missions of the other regions: art/regiondata/tales.py.)"""
import json, os, re, sys
sys.path[:0] = [os.path.join(os.path.dirname(os.path.abspath(__file__)), 'art')]
import numpy as np
import regions
from regions import T, sp, it, obj, read, write, jdump, section
K = lambda t: f'{t}_PokemonCenter_1F_Frlg'; H = lambda t: f'{t}_PokemonCenter_1F'; J = lambda t: f'Johto_{t}_Center'; FIRST = 0x5B
def q(key, at, gfx, text, ask, mid, later, after, items='', mons='', level=25, need=''): return locals()
def say(key, at, gfx, text, after): return dict(key=key, at=at, gfx=gfx, text=text, after=after, ask='')   # the first half of an errand
QUESTS = [
 q('Lampada', K('ViridianCity'), 'LITTLE_BOY_FRLG', 'O meu pai disse que um rato que acende lâmpadas mora na FLORESTA DE VIRIDIAN. Eu nunca vi! / Você me mostra um PIKACHU?', 'mon:PIKACHU', 'As bochechas dele fazem CRIC! Que demais! / Toma, eu achei isto debaixo de uma árvore. Acho que é dele.', 'Ele se esconde no mato alto. Eu espero aqui, tá?', 'Um dia eu vou ter um PIKACHU igualzinho!', 'LIGHT_BALL'),
 q('Fada', K('PewterCity'), 'GIRL_3', 'Eu escrevo sobre a dança da lua. Dizem que no MONTE LUA há fadas que dançam! / Me mostra uma CLEFAIRY? É para o meu livro!', 'mon:CLEFAIRY', 'Que orelhinhas! Fique parada... Pronto, desenhei! / Leve estas pedras. Elas caíram do céu na noite da dança.', 'O MONTE LUA fica logo depois da ROTA 3. Boa sorte!', 'O livro vai se chamar: A FADA E O VIAJANTE. Você é o viajante!', 'MOON_STONE:2'),
 say('Carta1', K('CeruleanCity'), 'OLD_WOMAN_FRLG', 'O meu irmão trabalha em FUCHSIA, e o correio nunca chega lá. / Você pode dizer a ele que a mãe sarou e que eu fiz o bolo de sempre? Ele fica no CENTRO POKéMON.', 'O meu irmão fica no CENTRO POKéMON de FUCHSIA. Diga que a mãe sarou!'),
 q('Carta2', K('FuchsiaCity'), 'OLD_MAN_1', 'Faz meses que eu não tenho notícias de casa. A minha irmã vive em CERULEAN.', 'after:Carta1', 'O quê? A mãe SAROU? E tem BOLO?! / Você atravessou KANTO inteira para me contar... Este ovo chocou hoje. Fique com ele, eu vou para casa!', 'Se você passar por CERULEAN, veja se ela está bem.', 'Vou levar três fatias para a viagem.', 'LUCKY_EGG', 'HAPPINY', 30),
 q('Sede', K('VermilionCity'), 'SAILOR_FRLG', 'Remei de ORANGE até aqui e a minha água acabou. / Me arruma três ÁGUAS FRESCAS? Eu trouxe um passageiro que você não encontra em KANTO!', 'item:FRESH_WATER:3', 'Glub, glub... Aaah! Salvou a minha vida! / Olha só quem pulou da minha rede.', 'Tem uma máquina de bebidas na loja de CELADON.', 'Ele canta melhor do que eu.', '', 'POPPLIO', 25),
 q('Manto', K('LavenderTown'), 'CHANNELER', 'Os espíritos da TORRE me pedem um favor: querem que alguém goste deles. / Você anda com um HAUNTER? Um que confie em você?', 'mon:HAUNTER', 'Ele gargalha quando você chega perto. É assim que eles dizem obrigado. / Este pano negro era do meu mestre. Certos fantasmas crescem com ele.', 'Eles moram na TORRE POKéMON. Trate bem, e um GASTLY cresce.', 'A TORRE dormiu em paz esta noite.', 'REAPER_CLOTH:2 LINKING_CORD:2'),
 q('Disfarce', K('CeladonCity'), 'LITTLE_GIRL_FRLG', 'Eu quero montar uma barraquinha de limonada, mas eu bebi tudo... / Você me traz três LIMONADAS?', 'item:LEMONADE:3', 'Oba! A sua é de graça. Digo, a minha! / Um bichinho de pano mora na minha barraca. Ele quer ir com você!', 'A máquina fica no terraço da loja!', 'Vendi duas! Uma para mim e uma para mim.', '', 'MIMIKYU_DISGUISED@SPELL_TAG', 30),
 q('Polígono', K('SaffronCity'), 'SCIENTIST_1', 'Eu criei a versão nova do PORYGON, mas a SILPH perdeu o original! / Se você tiver um PORYGON, eu dou o programa inteiro. E o... outro. O que não foi testado.', 'mon:PORYGON', 'O original! Que polígonos limpos! / Aqui: a MELHORIA e o DISCO ESTRANHO. Um pede troca, mas estes cabos fazem o mesmo trabalho.', 'O cassino de CELADON dá PORYGON de prêmio. Que vergonha, eu sei.', 'Versão 2.0! E a Z... não me processe.', 'UPGRADE DUBIOUS_DISC LINKING_CORD:2'),
 q('Armadura', K('CinnabarIsland'), 'HIKER_FRLG', 'Fiz um PROTETOR com a pedra do vulcão. É para o POKéMON mais cabeça-dura que existe! / Me mostra um RHYDON?', 'mon:RHYDON', 'Serviu direitinho! Digo, ficou apertado. Mais um nível e ele estoura! / Leve o PROTETOR e um cabo. Um sem o outro não funciona.', 'RHYHORN vive na ZONA SAFARI e cresce no nível 42.', 'Um dia eu faço um para mim.', 'PROTECTOR LINKING_CORD'),
 q('Broto', J('Violet'), 'EXPERT_M', 'A TORRE BROTO balança como um BELLSPROUT ao vento. É assim que se ensina humildade. / Traga um para meditar comigo.', 'mon:BELLSPROUT', 'Ele balança. Eu balanço. Tudo balança. / Uma folha de HISUI caiu do meu sonho. Leve.', 'BELLSPROUT cresce nas rotas daqui perto.', 'Ommm... BELLSPROUT... Ommm...', 'LEAF_STONE SUN_STONE'),
 q('Evolucao', J('Goldenrod'), 'BEAUTY_FRLG', 'Eu coleciono todas as formas do EEVEE, mas nunca vi um que ainda não escolheu. / Me mostra o seu EEVEE?', 'mon:EEVEE', 'Ele pode ser tudo. TUDO! Que lindo. / Leve as pedras que me sobraram. Deixe que ele escolha.', 'O BILL gosta de dar EEVEE para as pessoas. Ele mora por aqui, sabia?', 'Oito formas. Oito irmãs dançarinas. Coincidência?', 'FIRE_STONE WATER_STONE THUNDER_STONE'),
 q('Leite', J('Olivine'), 'SAILOR_FRLG', 'O AMPHAROS do farol já sarou, mas o filhote dele só toma LEITE MOOMOO. / Você me traz três garrafas?', 'item:MOOMOO_MILK:3', 'Olha só como ele bebe! A cauda acendeu! / Ele olha para o mar o dia todo. Leve-o para conhecer o mundo.', 'A fazenda e as lojas de JOHTO vendem LEITE MOOMOO.', 'O farol piscou duas vezes. É tchau, em língua de AMPHAROS.', '', 'MAREEP@AMPHAROSITE', 225),
 q('Cigarra', H('RustboroCity'), 'BOY_1', 'A ROXANNE disse que uma cigarra deixa um FANTASMA para trás quando cresce. Ninguém acredita em mim! / Me mostra um NINCADA?', 'mon:NINCADA', 'É esse! Quando ele evoluir, deixe um lugar vazio no time e uma POKé BOLA na mochila! / Com isto ele cresce logo.', 'NINCADA vive na ROTA 116, aqui do lado.', 'Tirei dez no trabalho! A ROXANNE quase desmaiou.', 'RARE_CANDY:3 POKE_BALL:5'),
 q('Cha', H('VerdanturfTown'), 'EXPERT_F', 'Eu conserto xícaras. As de GALAR e as de KITAKAMI são as mais teimosas: algumas têm dono. / Traga três doses de LEITE MOOMOO e eu conto o segredo.', 'item:MOOMOO_MILK:3', 'Com leite fica melhor. Escute: a xícara barata esconde o fantasma comum, a rara esconde o antigo. / Leve as quatro. E a GUIRLANDA de brinde, os SLOWPOKE de GALAR adoram.', 'Leite MOOMOO de verdade é o de JOHTO. O navio passa por lá.', 'Mais uma xícara? Esta não morde. Quase nunca.', 'CRACKED_POT CHIPPED_POT UNREMARKABLE_TEACUP MASTERPIECE_TEACUP GALARICA_WREATH'),
 say('Barco1', H('DewfordTown'), 'OLD_MAN', 'Eu e o meu neto jogamos a mesma partida de xadrez há dez anos, por carta. Ele mora em LILYCOVE. / Diga a ele: BISPO TOMA TORRE. Só isso. Ele vai entender.', 'BISPO TOMA TORRE. O meu neto fica no CENTRO POKéMON de LILYCOVE.'),
 q('Barco2', H('LilycoveCity'), 'BOY_3', 'Estou esperando a jogada do meu avô, de DEWFORD. Já faz oito meses...', 'after:Barco1', 'BISPO toma TORRE?! Aquele velho esperto! Ele me deu xeque! / Você trouxe a melhor carta do ano. Este aqui sempre vigia o tabuleiro. Agora vai vigiar você.', 'Se for a DEWFORD, dê um abraço nele por mim.', 'Já respondi: REI foge para casa. Eu vou visitá-lo no domingo.', 'BIG_NUGGET', 'PAWNIARD', 45),
 q('Desejo', H('MossdeepCity'), 'SCIENTIST_1', 'A cada mil anos um cometa passa, e alguém acorda por sete dias para ouvir três desejos. / O cometa passou ontem! O CENTRO ESPACIAL ouviu uma voz. Ela só responde a um CAMPEÃO que traga três PEDAÇOS DE ESTRELA.', 'item:STAR_PIECE:3', 'As fitas se mexeram... Abriu os olhos! / Ela não quer dar desejos. Ela quer um amigo que fique acordado com ela.', 'PEDAÇO DE ESTRELA aparece onde caem meteoros, e nas regiões distantes.', 'Eu fiz um desejo assim mesmo. Não conto qual.', '', 'JIRACHI@STAR_PIECE', 60, 'champion'),
]
# species the third version left out: (map, table, place in it, species)
WILD = [('ROUTE102', 'land_mons', 8, 'SURSKIT'), ('ROUTE102', 'water_mons', 3, 'SURSKIT'), ('ROUTE111', 'water_mons', 3, 'SURSKIT'), ('ROUTE114', 'land_mons', 6, 'ZANGOOSE'), ('ROUTE114', 'land_mons', 9, 'ZANGOOSE'),
        ('METEOR_FALLS_1F_1R', 'land_mons', 6, 'LUNATONE'), ('METEOR_FALLS_1F_1R', 'land_mons', 7, 'LUNATONE'), ('METEOR_FALLS_B1F_2R', 'land_mons', 5, 'LUNATONE'), ('MT_PYRE_EXTERIOR', 'land_mons', 6, 'MEDITITE'), ('MT_PYRE_EXTERIOR', 'land_mons', 9, 'MEDITITE'), ('VICTORY_ROAD_1F', 'land_mons', 5, 'MEDITITE'), ('VICTORY_ROAD_B1F', 'land_mons', 7, 'MEDICHAM')]
flag = lambda k: 'FLAG_SAGA_QUEST_'+regions.snake(k)
def script(t):
    s = 'Quest_EventScript_'+t['key']; f = flag(t['key']); out = f'{s}::\n\tlock\n\tfaceplayer\n\tgoto_if_set {f}, {s}_Done\n'
    if not t['ask']: return out+f'\tmsgbox {s}_Text, MSGBOX_DEFAULT\n\tsetflag {f}\n\trelease\n\tend\n\n{s}_Done::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'+T(s+'_Text', t['text'])+T(s+'_After', t['after'])
    kind, what, *much = t['ask'].split(':'); much = much[0] if much else '1'; go, texts = regions.Region.gives(HERE(t['level']), s, t, 0)
    out += f'\tmsgbox {s}_Text, MSGBOX_DEFAULT\n'+(f'\tgoto_if_unset FLAG_SYS_GAME_CLEAR, {s}_Later\n' if t['need'] == 'champion' else '')
    out += dict(mon=lambda: f'\tcheckspecies SPECIES_{sp(what)}\n\tgoto_if_eq VAR_RESULT, FALSE, {s}_Later\n', item=lambda: f'\tcheckitem ITEM_{it(what)}, {much}\n\tgoto_if_eq VAR_RESULT, FALSE, {s}_Later\n', after=lambda: f'\tgoto_if_unset {flag(what)}, {s}_Later\n')[kind]()
    out += f'\tmsgbox {s}_Mid, MSGBOX_DEFAULT\n{go}'+(f'\tremoveitem ITEM_{it(what)}, {much}\n' if kind == 'item' else '')+f'\tsetflag {f}\n{s}_Done::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n{s}_Later::\n\tmsgbox {s}_LaterText, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
    return out+texts+T(s+'_Text', t['text'])+T(s+'_Mid', t['mid'])+T(s+'_LaterText', t['later'])+T(s+'_After', t['after'])
class HERE:
    def __init__(self, level): self.n = level
    def real(self, _): return self.n
def main():
    for t in QUESTS: t['key'] = t['key'].replace('í', 'i')
    write('data/scripts/saga_quests.inc', '@ Generated by tools/saga/quests.py\n'+''.join(map(script, QUESTS)))
    b, e = '// Quests begin (tools/saga/quests.py): saves use these numbers', '// Quests end'; assert FIRST+len(QUESTS) <= 0x80
    section('include/constants/saga_flags.h', b, e, '\n'.join(f'#define {flag(t["key"]):<43} (SAGA_STORY_FLAGS_START + 0x{FIRST+i:02X})' for i, t in enumerate(QUESTS)), '// Regions after Johto: a bank')
    if 'saga_quests.inc' not in read('data/event_scripts.s'): write('data/event_scripts.s', read('data/event_scripts.s').replace('\t.include "data/scripts/saga_dens.inc"\n', '\t.include "data/scripts/saga_dens.inc"\n\t.include "data/scripts/saga_quests.inc"\n', 1))
    for t in QUESTS:
        f = f'data/maps/{t["at"]}/map.json'; d = json.loads(read(f)); s = 'Quest_EventScript_'+t['key']; o = [x for x in d['object_events'] if x['script'] != s]; ex = [(w['x'], w['y']) for w in d['warp_events']]; door = next(w for w in ex if w[1] == 8)
        lay = d['layout']; _, dist = regions.inside(lay, door); taken = [(x['x'], x['y']) for x in o]
        c = regions.spots(lay, [door]+[w for w in ex if w != door], 1, np.random.default_rng(len(t['key'])), taken+[(7, 3), (7, 4), (7, 5), (7, 6), (7, 7), (1, 6), (2, 6)])[0]; assert c in dist and c not in taken
        new = obj(t['gfx'], int(c[0]), int(c[1]), s, move='MOVEMENT_TYPE_LOOK_AROUND'); d['object_events'] = o+[new]; jdump(f, d)
    W = json.loads(read('src/data/wild_encounters.json')); n = 0
    for e in W['wild_encounter_groups'][0]['encounters']:
        for m, k, i, s in WILD:
            if e['map'] == 'MAP_'+m and k in e: e[k]['mons'][i]['species'] = 'SPECIES_'+s; n += 1
    assert n >= len(WILD); jdump('src/data/wild_encounters.json', W); print(len(QUESTS), 'missions')
if __name__ == '__main__': main()
