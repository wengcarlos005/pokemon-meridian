"""What every region after Johto shares: the people of the roads, their words, services and scripts. ' / ' opens a new text box."""

MEN = 'Caio Davi Enzo Hugo Igor Joel Kaua Leandro Mauro Nilo Otto Pedro Raul Saulo Tomas Ugo Vitor Wagner Yuri Zeca Artur Bento Ciro Danilo Edu Fabio Gil Heitor Ivan Jonas Lauro Murilo Nando Oscar Paulo Rui Samuel Tiago Vasco Breno Cesar Diego Elias Felipe Gustavo Iuri Juca Lucio Marcos Noel'.split()
WOMEN = 'Alice Bia Clara Duda Elisa Flora Gabi Helena Iris Julia Kelly Lara Marina Nina Olga Paula Rita Sofia Tais Ursula Vera Yara Zoe Aline Bruna Carla Dora Ester Fernanda Gisele Hebe Isis Janaina Lia Malu Noemi Pilar Raquel Selma Teresa Vivi Wanda Yasmin Amanda Bela Celia Debora Eva Fatima Ingrid'.split()

# class, picture, overworld sprite, sex, music
K = dict(
 young=('Youngster Frlg', 'Youngster Frlg', 'YOUNGSTER_FRLG', 'Male', 'Male'), lass=('Lass Frlg', 'Lass Frlg', 'LASS_FRLG', 'Female', 'Girl'), bug=('Bug Catcher Frlg', 'Bug Catcher Frlg', 'BUG_CATCHER_FRLG', 'Male', 'Male'),
 hiker=('Hiker Frlg', 'Hiker Frlg', 'HIKER_FRLG', 'Male', 'Hiker'), camper=('Camper Frlg', 'Camper Frlg', 'CAMPER_FRLG', 'Male', 'Male'), picnic=('Picnicker Frlg', 'Picnicker Frlg', 'PICNICKER_FRLG', 'Female', 'Girl'),
 fisher=('Fisherman Frlg', 'Fisherman Frlg', 'FISHER', 'Male', 'Hiker'), sailor=('Sailor Frlg', 'Sailor Frlg', 'SAILOR_FRLG', 'Male', 'Male'), belt=('Black Belt Frlg', 'Black Belt Frlg', 'BLACK_BELT_FRLG', 'Male', 'Intense'), crush=('Crush Girl Frlg', 'Crush Girl Frlg', 'CRUSH_GIRL', 'Female', 'Intense'),
 biker=('Biker Frlg', 'Biker Frlg', 'BIKER', 'Male', 'Dangerous'), ace_m=('Cooltrainer Frlg', 'Cooltrainer M Frlg', 'COOLTRAINER_M', 'Male', 'Cool'), ace_f=('Cooltrainer Frlg', 'Cooltrainer F Frlg', 'COOLTRAINER_F', 'Female', 'Cool'), psy=('Psychic Frlg', 'Psychic M Frlg', 'PSYCHIC_M', 'Male', 'Intense'),
 channel=('Channeler Frlg', 'Channeler Frlg', 'CHANNELER', 'Female', 'Suspicious'), nerd=('Super Nerd Frlg', 'Super Nerd Frlg', 'POKE_MANIAC_FRLG', 'Male', 'Suspicious'), sci=('Scientist Frlg', 'Scientist Frlg', 'SCIENTIST', 'Male', 'Suspicious'), beauty=('Beauty Frlg', 'Beauty Frlg', 'BEAUTY_FRLG', 'Female', 'Female'),
 gent=('Gentleman Frlg', 'Gentleman Frlg', 'GENTLEMAN_FRLG', 'Male', 'Rich'), hex=('Hex Maniac', 'Hex Maniac', 'HEX_MANIAC', 'Female', 'Suspicious'), kindler=('Kindler', 'Kindler', 'MAN_3', 'Male', 'Hiker'), ninja=('Ninja Boy', 'Ninja Boy', 'NINJA_BOY', 'Male', 'Suspicious'),
 expert_m=('Expert', 'Expert M', 'EXPERT_M', 'Male', 'Intense'), expert_f=('Expert', 'Expert F', 'EXPERT_F', 'Female', 'Intense'), school=('School Kid', 'School Kid M', 'SCHOOL_KID_M', 'Male', 'Male'), rich=('Rich Boy', 'Rich Boy', 'RICH_BOY', 'Male', 'Rich'),
 parasol=('Parasol Lady', 'Parasol Lady', 'WOMAN_5', 'Female', 'Female'), guitar=('Guitarist', 'Guitarist', 'MAN_5', 'Male', 'Cool'), dragon=('Dragon Tamer', 'Dragon Tamer', 'MAN_4', 'Male', 'Cool'), pokefan=('Pokefan', 'Pokefan F', 'POKEFAN_F', 'Female', 'Twins'),
 bike_m=('Triathlete', 'Running Triathlete M', 'RUNNING_TRIATHLETE_M', 'Male', 'Male'), bike_f=('Triathlete', 'Running Triathlete F', 'RUNNING_TRIATHLETE_F', 'Female', 'Female'), tuber=('Tuber F', 'Tuber F', 'TUBER_F', 'Female', 'Girl'), swim_f=('Swimmer F Frlg', 'Swimmer F Frlg', 'SWIMMER_F_LAND', 'Female', 'Swimmer'), swim_m=('Swimmer M Frlg', 'Swimmer M Frlg', 'SWIMMER_M_LAND', 'Male', 'Swimmer'))
KINDS = dict(road='young lass camper picnic school ace_m ace_f', woods='bug lass picnic camper bug young', mountain='hiker camper picnic belt hiker ace_f', canyon='hiker biker nerd ace_m', coast='fisher sailor tuber swim_f swim_m picnic', bridge='fisher sailor swim_f swim_m', desert='hiker nerd ace_f psy', ice='hiker ace_m ace_f bike_f',
 wild='ace_m ace_f bug hiker expert_m', jungle='bug picnic crush camper', city='school rich lass bike_m bike_f gent guitar biker', gym='ace_m ace_f young lass', fight='belt crush', water='swim_f swim_m sailor fisher', ghost='channel hex', psychic='psy hex', rock='hiker camper picnic', steel='sci hiker nerd', electric='guitar nerd school',
 fire='kindler biker', ice_gym='ace_f ace_m bike_f', flower='lass beauty picnic parasol', dragons='dragon ace_f ace_m', dark='biker nerd hex', fairy='parasol lass beauty', poison='biker nerd ninja', bugs='bug nerd lass', bird='ace_f young bike_m', style='beauty rich gent', elite='ace_m ace_f expert_m expert_f')
WHO = dict(meadow='road', woods='woods', mountain='mountain', canyon='canyon', coast='coast', bridge='bridge', desert='desert', ice='ice', wild='wild', jungle='jungle', city='city', road='city')

TALK = [s.strip().split('|') for s in '''
Os meus tênis novos correm sozinhos!|Só não correm da derrota...|Tênis novos, bolhas novas.
Achei uma pedra que parece um POKéMON. Olha!|Era só uma pedra.|Ela até tem olhinhos. Eu juro!
Você tem cara de quem veio de longe!|De longe e muito forte!|Conta como é a comida de lá?
Parou, olhou, batalhou! É a regra da estrada.|A regra não falava em perder.|Quem perde conta a história. Também é regra.
Eu treino aqui desde que o sol nasceu.|E ele ainda nem se pôs...|Amanhã eu acordo mais cedo ainda.
Shhh! Tem um POKéMON raro por aqui.|Assustei todo mundo com o meu grito.|Se você ouvir um barulhinho, é ele!
O meu time comeu bem hoje. Azar o seu!|Comeram demais, eu acho.|Barriga cheia não ganha batalha, aprendi.
Aposto que o seu POKéMON é bonito. Mostra!|É bonito e bate forte!|Posso só fazer um carinho nele?
Estou a três vitórias do meu recorde!|Continuo a três vitórias...|O meu recorde é três. Não ria.
A minha avó me ensinou esse golpe!|Ela vai ficar sabendo disso.|Ela pediu para você visitar um dia.
O vento virou. Sinal de batalha!|Virou para o seu lado.|Quando ele vira de novo, me avisa.
Não me subestime, eu li o manual inteiro!|O manual não tinha você.|Vou escrever um capítulo novo.
Você tem INSÍGNIAS? Então serve!|Agora eu sei como você as ganhou.|Vou atrás das minhas também.
Este lugar é meu ponto de treino!|Tudo bem, a gente divide.|A vista daqui compensa qualquer derrota.
Eu coleciono batalhas. Faltava a sua!|Essa vai para a parte triste do álbum.|Página doze: você, sorrindo.
Quase cochilei. Que bom que você veio!|Agora sim, vou dormir.|Zzz... mais uma... zzz...
Vamos ver se o seu laço é de verdade!|É de verdade, sim.|Cuide deles. Eles cuidam de você.
Eu perdi uma aposta e tenho que batalhar com todos!|Mais uma para a conta...|Só faltam noventa e sete.
Um viajante! Traz notícias de outras terras?|A notícia é que eu perdi.|Dizem que os MERIDIANOS estão se mexendo.
O meu parceiro veio de muito longe, sabia?|Ele estranhou o clima.|Um dia volto com ele para a terra dele.
Rápido, antes que comece a chover!|Choveu em cima de mim.|Eu devia ter trazido um guarda-chuva.
Todo mundo aqui me conhece. Agora você também!|E agora eu conheço você.|Fala para eles que eu lutei bem!
Esta trilha só tem gente forte.|E você é uma delas.|Depois daqui fica ainda mais difícil.
Eu sigo os treinadores fortes por aí.|Achei quem eu procurava!|Vou seguir você de longe. Bem de longe.
Um dia ainda vou para a LIGA!|Um dia. Hoje não.|Deixa um lugar para mim lá.
Vi você andando e pensei: é agora!|Pensei errado.|Eu penso rápido demais.
Meus POKéMON estavam com saudade de batalha.|Agora estão com saudade da cama.|Eles gostaram de você. Eu também.
Ei! Olho no olho é desafio!|Vou andar olhando para o chão.|Achei uma moeda assim, uma vez.
Já fui mais jovem, mas nunca fui mais forte!|Fui mais forte, sim. Ontem.|A estrada ensina quem anda nela.
A minha tática é secreta. Observe!|Você observou bem demais.|Vou inventar outra ainda mais secreta.
Escute o chão. Ele conta quem vem vindo.|Ele não contou que era você.|Agora ele diz que está na hora do lanche.
Quem ganhar fica com o caminho livre!|O caminho é todo seu.|Boa viagem. De verdade.
Fiz uma promessa: não perder hoje.|O dia ainda não acabou... acabou?|Prometo de novo amanhã.
Já viu um POKéMON tão bem penteado?|Desmanchou tudo!|Duas horas de escova, no mínimo.
Quero um retrato da minha vitória!|Pode apagar essa foto.|Fica a foto da amizade, então.
Dizem que uma lenda dorme nesta região.|Quem dormiu no ponto fui eu.|Se ela acordar, eu quero estar perto.
O meu time é pequeno, mas é família.|A família precisa de descanso.|Ninguém fica para trás. Nunca.
Aqui não passa ninguém sem treinar!|Você passou por cima.|Treino é todo dia, chuva ou sol.
Eu estava esperando alguém melhor que o eco.|O eco nunca me venceu.|Olá-á-á! Viu? Ele é educado.
Cuidado, eu fico bravo quando perco!|Hum. Nem fiquei tão bravo.|Acho que estou crescendo.
Peguei o ônibus errado e vim parar aqui.|Hoje nada dá certo.|Pelo menos a paisagem é linda.
Troquei figurinhas o dia todo. Hora da ação!|Troco esta derrota por uma figurinha?|Tenho três repetidas, quer?
Diga as suas últimas palavras... de incentivo!|Que palavras duras!|Obrigado pela força. Literalmente.
Eu nunca vi essa tática nos livros.|Vou ter que comprar outro livro.|Capítulo um: não subestime viajantes.
O chão daqui treme quando alguém forte chega.|Tremeu tudo!|Ou será que era a minha perna?
O café acabou, a coragem não!|Agora acabaram os dois.|O próximo café é por sua conta.
Se eu ganhar, você me conta o seu segredo!|Então conta mesmo assim?|Amizade? Só isso? Uau.
Eu só batalho em dia bonito. Hoje está lindo!|Ficou nublado de repente.|Amanhã faz sol outra vez.
Os meus pais não sabem que eu estou aqui.|Eles vão saber agora...|Não conta para eles, por favor!
Eu desenhei esta batalha antes dela acontecer!|No desenho eu ganhava.|Vou borrar o final.
O silêncio daqui é bom para pensar... e lutar!|Pensei pouco, lutei menos.|Escute. Nem uma folha.
Meu amigo disse que eu não teria coragem!|Coragem eu tive.|Vou contar para ele que foi por pouco.
Você anda como quem já venceu muita gente.|Mais uma para a sua lista.|Continue. Eu torço por você.
Isso no seu cinto é uma POKé BALL ou está feliz em me ver?|Era uma POKé BALL. Seis.|Eu devia contar antes de falar.
Vou te mostrar como se faz nesta região!|Aqui a gente também perde, às vezes.|Volte sempre. Mas avise antes.
Perdi o meu chapéu e a minha paciência!|E agora a batalha.|Se achar um chapéu, é meu.
Faz dias que eu não vejo ninguém.|Que bom ver alguém. Mesmo assim.|Fica mais um pouquinho?
O segredo é respirar fundo.|Fiquei sem ar!|Inspira... expira... perde... aprende.
Esse caminho leva longe. Você aguenta?|Aguenta e sobra.|Bebe água e não corre na descida.
Quem me vencer ganha o meu respeito!|Todinho seu.|Guarde bem. Eu dou pouco.
'''.strip().split('\n')]
assert all(len(t) == 3 for t in TALK)

class trainer_pool:
    def __init__(self, rng): self.rng = rng; self.m, self.w, self.t = [list(rng.permutation(v)) for v in (MEN, WOMEN, range(len(TALK)))]; self.n = {}
    def take(self, kind):
        v = KINDS[kind].split(); i = self.n[kind] = self.n.get(kind, int(self.rng.integers(0, 9)))+1; cls, pic, gfx, sex, music = K[v[i % len(v)]]; names = self.m if sex == 'Male' else self.w; name = str(names.pop(0)); names.append(name); t = int(self.t.pop(0)); self.t.append(t); a, b, c = TALK[t]
        return dict(cls=cls, pic=pic, gfx=gfx, name=name.upper(), sex=sex, music=music, intro=a, lose=b, after=c)

PEOPLE = 'WOMAN_1_FRLG WOMAN_2_FRLG WOMAN_3_FRLG BOY BALDING_MAN FAT_MAN_FRLG OLD_MAN_1 OLD_WOMAN_FRLG GENTLEMAN_FRLG LITTLE_GIRL_FRLG LITTLE_BOY_FRLG YOUNGSTER_FRLG LASS_FRLG MAN COOLTRAINER_M COOLTRAINER_F HIKER_FRLG SAILOR_FRLG'.split()
TIPS = '''Segure B para andar devagar. O jogo já corre por você!
Um POKéMON de outra região sempre estranha o clima. Mas eles se adaptam rápido.
Na MOCHILA, os TM nunca acabam. Pode ensinar o mesmo golpe para o time inteiro!
Já viu um brilho no matinho? São raros, mas aparecem mais do que antigamente.
Líderes guardam o melhor POKéMON para o final. Guarde o seu também.
Se a estrada estiver fechada, procure o GINÁSIO mais próximo. Sempre funciona.
Eu troquei um POKéMON com um marinheiro. Ele jurou que vinha das ILHAS LARANJA!
O S.S. MERIDIAN para no cais da primeira cidade. De lá se vai a qualquer porto.
O vendedor de paletó, na loja, tem coisas que só existem nesta região.
Dizem que as lendas só aparecem para quem já provou o seu valor.
De noite a cidade fica linda. Olhe só as janelas acesas!
A MEGA EVOLUÇÃO pede uma pedra e muita confiança. Mais confiança que pedra.
Os treinadores daqui gostam de POKéMON de fora. Cuidado com as surpresas!
Descansar também é treinar. Foi o que a enfermeira me disse.
Um amigo meu ganhou um filhote raro só por visitar todas as casas da cidade.
Perdeu para um líder? Troque a ordem do time. Muda tudo!
Dizem que cada região treme um pouquinho quando um CAMPEÃO chega.
Pescar com paciência traz mais do que MAGIKARP. Às vezes.
O CENTRO POKéMON é de graça no mundo inteiro. Isso não é lindo?
Eu quero ver o mundo todo antes de escolher onde morar.
Guarde uma POKé BALL boa para o dia em que uma lenda olhar para você.
Um forasteiro venceu todos os líderes ano passado. Usava um boné vermelho.
O meu filho partiu com um POKéMON só. Voltou com seis e um diploma.
Tem gente que atravessa a grama alta correndo. Eu prefiro dar bom-dia.
Se achar um caminho com degraus, lembre: descer é fácil, subir nem tanto.
Os mais velhos dizem que os MERIDIANOS ligam todas as regiões por baixo do mar.
Cada INSÍGNIA abre uma estrada nova. É assim que a LIGA cuida de todos.
Tem um POKéMON que só gosta de quem fala baixinho com ele.
Na minha terra, a gente cumprimenta batalhando. Vocês também?'''.split('\n')
WORKERS = '''A estrada está em obras. / Quem tem {n} INSÍGNIA{S} pode passar com capacete!
POKéMON bravos lá na frente! / Só deixo passar quem tem {n} INSÍGNIA{S} desta região.
Ordem da LIGA: daqui para a frente, só com {n} INSÍGNIA{S}. / O GINÁSIO mais próximo resolve isso.
Caiu uma pedra enorme no caminho. / Estamos tirando! Com {n} INSÍGNIA{S} você ajuda a gente.
A trilha é perigosa depois daqui. / Volte com {n} INSÍGNIA{S} e eu abro com prazer.
Neblina fechada adiante. / Quem tem {n} INSÍGNIA{S} sabe o que faz. Os outros esperam.
Estou contando os treinadores que passam. / Hoje só conto quem tem {n} INSÍGNIA{S}.'''.split('\n')
CRIES = ['Nhá?', 'Grrr... ron ron.', 'Pii! Pii!', 'Guu?', '(Ele cheira a sua mochila.)', '(Ele abana o rabo.)', '(Ele quer brincar!)', 'Huuum!', '(Ele dorme de olho aberto.)', '(Ele encosta em você.)']

# Pokemon from far away in the hands of the people of each region: beginning, middle and end of the journey
FOREIGN = dict(
 orange=['TOTODILE BIDOOF YUNGOOS', 'LUCARIO CORVISQUIRE ROCKRUFF', 'MAGMORTAR ELECTIVIRE HAXORUS'],
 sinnoh=['SENTRET LILLIPUP BUNNELBY YAMPER', 'KROKOROK DOUBLADE LYCANROC CORVISQUIRE', 'HYDREIGON GOODRA DRAGAPULT TINKATON'],
 unova=['SHINX ZIGZAGOON FLETCHLING WOOLOO', 'LUXIO HERACROSS TALONFLAME CROBAT', 'GARCHOMP AEGISLASH CORVIKNIGHT TOGEKISS'],
 kalos=['SNIVY MAREEP PAWMI ROWLET', 'STARAPTOR EXCADRILL FLAAFFY PALOSSAND', 'METAGROSS CHANDELURE KINGAMBIT DRAGONITE'],
 alola=['PIKIPEK SKWOVET HOPPIP TEPIG', 'FLOATZEL BRELOOM DRAKLOAK SCRAFTY', 'SALAMENCE TYRANTRUM BAXCALIBUR ELECTIVIRE'],
 galar=['STARLY PIDOVE LECHONK LITTEN', 'BISHARP VIKAVOLT ROSERADE GOGOAT', 'KOMMO_O GARGANACL VOLCARONA WEAVILE'],
 paldea=['MAREEP WOOLOO FENNEKIN PATRAT', 'CENTISKORCH NOIVERN GALVANTULA TOXICROAK', 'DRAGAPULT TYRANITAR HAXORUS SALAMENCE'],
 hisui=['HOOTHOOT SENTRET TAILLOW LILLIPUP', 'RAPIDASH_GALAR NINETALES_ALOLA MACHAMP BRELOOM', 'TYRANITAR METAGROSS HYDREIGON DRAGAPULT'])

TOWN_MUSIC = 'MUS_LITTLEROOT MUS_OLDALE MUS_RG_CELADON MUS_RUSTBORO MUS_RG_VERMILLION MUS_FORTREE MUS_LILYCOVE MUS_SOOTOPOLIS MUS_RG_PEWTER'.split()
ROUTE_MUSIC = 'MUS_ROUTE101 MUS_ROUTE104 MUS_ROUTE110 MUS_ROUTE119 MUS_ROUTE120 MUS_RG_ROUTE24 MUS_RG_ROUTE11 MUS_ROUTE113 MUS_RG_SEVII_ROUTE'.split()

TEXTS = dict(
 Regions_Text_Boat='O S.S. MERIDIAN está ancorado na baía. / Quer que eu leve você a bordo?',
 Regions_Text_GotStarter='Ele pulou nos seus braços!',
 Regions_Text_NoRoom='Você não tem mais lugar para outro POKéMON!',
 Regions_Text_NotYet='Ainda não. Vença os líderes que vêm antes de mim e volte!',
 Regions_Text_NeedBadges='Só quem tem todas as INSÍGNIAS desta região pode me enfrentar aqui.',
 Regions_Text_Locked='A porta está trancada.',
 Regions_Text_LegendFled='Ele se levantou e sumiu num piscar de olhos. / Mas o ar ainda treme. Ele deve voltar aqui.',
 Regions_Text_GateOpens='Ah, é você! Pode passar, claro.')
SCRIPT = '''@ Generated by tools/saga/art/regions.py from regiondata/common.py

Regions_EventScript_Boat::
	lock
	faceplayer
	msgbox Regions_Text_Boat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	release
	end

Regions_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Regions_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Regions_Mart_Items::
'''+''.join(f'\t.2byte ITEM_{i}\n' for i in 'POKE_BALL GREAT_BALL ULTRA_BALL TIMER_BALL QUICK_BALL DUSK_BALL SUPER_POTION HYPER_POTION MAX_POTION FULL_HEAL REVIVE MAX_REPEL ESCAPE_ROPE'.split())+'''	pokemartlistend

Regions_EventScript_NoRoom::
	msgbox Regions_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Regions_EventScript_NotYet::
	msgbox Regions_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Regions_EventScript_NeedBadges::
	msgbox Regions_Text_NeedBadges, MSGBOX_DEFAULT
	release
	end

Regions_EventScript_GateOpens::
	msgbox Regions_Text_GateOpens, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

Regions_EventScript_RiftCloses::
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Regions_EventScript_Release::
Regions_EventScript_End::
	closemessage
	release
	end

'''
