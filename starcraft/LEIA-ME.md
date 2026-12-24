# StarCraft no Brisa OS (Stratagus + Stargus)

App **StarCraft** da Loja do Brisa OS, para o tablet Ainol Novo 7 (Allwinner A13). Roda o **StarCraft** (Blizzard,
1998) com o **Stratagus**, um motor livre de estratégia em tempo real, e os scripts livres do **Stargus**, que
ensinam o Stratagus a jogar StarCraft. O que está nesta pasta é nosso e livre: pacotes do Buildroot, patch,
receita da Loja, lançador, ícone, a tela de ajuda e dois utilitários de conversão. **Os dados do jogo não estão aqui
e nunca vão estar**: cada pessoa usa os do próprio CD.

| | |
|---|---|
| Motor | Stratagus, commit `f9e030b` (23/11/2026, versão interna 3.3.3): <https://github.com/Wargus/stratagus> |
| Scripts + extrator | Stargus, commit `b6b90dc` (16/11/2026): <https://github.com/Wargus/stargus> |
| Dependências do motor | Wargus/dependencies, commit `f6d8876` (Lua 5.1 e tolua++ embutidos, mdns, spiritless_po) |
| Licença | GPL-2.0 (motor e scripts) |
| Fontes (sha256) | stratagus `43d351c0…916d`, stargus `72bb16f2…f5a0`, dependencies `c0a1e3a2…885a` (ver `.hash`) |
| Patch nosso | `stratagus/0001`: **segurar o dedo parado = botão direito** (mover/atacar); arrastar = caixa de seleção |
| Ícone | desenho próprio ("SC"), estilo dos ícones do Brisa |

> **O que funciona (honestamente):** o Stargus ainda está **em desenvolvimento**. As **partidas avulsas contra o
> computador** (menu *Single player → mapa*) são a parte jogável: Terran, Zerg e Protoss, construção, coleta,
> combate. A **campanha** abre, mas tem falhas (gatilhos de missão e diálogos incompletos). Sem vídeos (os filmes
> do CD não são convertidos, e o Theora foi desligado para poupar o tablet). O Brood War (expansão) **não é
> suportado** pelo Stargus.

## O que você precisa ter

O **StarCraft original** para Windows (o CD de 1998 ou uma instalação dele no PC).

| Versão | Serve? | Observação |
|---|---|---|
| **CD do StarCraft** (1998, qualquer idioma) | ✅ | o startool lê o `INSTALL.EXE` do CD (que é um arquivo MPQ) |
| **Pasta instalada no PC** com `StarDat.mpq` (e o `StarCraft.mpq` copiado do CD) | ✅ | **testado** (no notebook): `STARDAT.MPQ` de 66.184.491 bytes, `StarCraft.mpq` de 601.389.682 |
| CD do Brood War / `BrooDat.mpq` | ⚠️ | pode estar junto, mas o Stargus usa só o StarCraft "clássico" |
| **StarCraft: Remastered** / versão gratuita da Battle.net (2017+) | ❌ | formato novo (CASC); o startool do Brisa é compilado sem o CascLib |
| StarCraft 64 (Nintendo), StarCraft II | ❌ | outros jogos |

## Arquivos necessários (no tablet)

A pasta **`Jogos/StarCraft`** do cartão (`/mnt/cartao/Jogos/StarCraft`) com o resultado do startool, direto dentro
dela (ou numa subpasta, uma só):

| Item | Tamanho (testado) | Para quê |
|---|---|---|
| `extracted` (arquivo) | 6 bytes | marca da extração (o lançador procura por ele) |
| `graphics/` | 20 MB | unidades, construções, interface, terrenos |
| `sounds/` | 67 MB (Ogg Vorbis) | efeitos, vozes e música |
| `maps/` | 27 MB | 38 mapas para partidas avulsas |
| `campaigns/` | 11 MB | 34 missões das três campanhas |
| `luagen/`, `palette/` | 6,5 MB | tabelas geradas pelo startool |

Total: **~130 MB**. Os scripts do jogo (`scripts/`) **não** precisam ir: vêm na Loja e o lançador liga sozinho.
Se a pasta vier com um `scripts/` (do instalador do Stargus no PC), ele é guardado como `scripts.pc.*` e o da Loja
entra no lugar (os scripts precisam casar com o motor do tablet). Preferências e jogos salvos ficam em
`/root/.stratagus/`.

## Passo a passo

### 1. Instalar o app

**Loja** no tablet → **Jogos** → **StarCraft** → **Instalar**. Sem os dados, aparece a tela *"Faltam os arquivos do
jogo"* (imagem `faltam-arquivos-800x480.png`): ela cria a pasta `Jogos/StarCraft` no cartão e tem os botões
**Procurar de novo**, **Abrir o Arquivos** e **Fechar**.

### 2. Converter os dados num computador (startool)

O startool lê os arquivos MPQ do StarCraft e converte tudo para PNG/Ogg. Ele roda num **PC** (leva ~3 minutos no
notebook; no tablet levaria muito mais e precisaria do CD inteiro lá).

**Linux (recomendado: mesma versão do tablet)**

```sh
# 1) código do Stargus no MESMO commit do tablet + as dependências embutidas
mkdir starcraft-pc && cd starcraft-pc
curl -L -o stargus.tar.gz https://github.com/Wargus/stargus/archive/b6b90dceb7d327909987580d680b8241bedd568b.tar.gz
curl -L -o deps.tar.gz https://github.com/Wargus/dependencies/archive/f6d8876065510eeb713033e253e942d6785b8577.tar.gz
tar xzf stargus.tar.gz && mv stargus-b6b90dce* stargus
mkdir -p stargus/third-party && tar xzf deps.tar.gz --strip-components=1 -C stargus/third-party
# 2) compilar só o startool (precisa de cmake, g++ e make; png, zlib, bzip2 e StormLib vêm embutidos)
cmake -S stargus -B build -DCMAKE_BUILD_TYPE=Release -DWITH_CASCLIB=OFF && make -C build -j4 startool
# 3) separar os MPQ (do CD: o próprio INSTALL.EXE; da instalação: StarDat.mpq e o StarCraft.mpq)
mkdir mpq && cp /caminho/do/jogo/STARDAT.MPQ mpq/stardat.mpq && cp /caminho/do/CD/INSTALL.EXE mpq/StarCraft.mpq
# 4) converter (rodar de dentro de stargus/, que tem o dataset/ que o startool lê)
mkdir -p ../StarCraft-tablet && ln -s "$PWD/mpq/stardat.mpq" ../StarCraft-tablet/
cd stargus && ../build/startool --sound --video "$PWD/../mpq" "$PWD/../../StarCraft-tablet"
rm ../../StarCraft-tablet/stardat.mpq ../../StarCraft-tablet/remove-*.mpq   # cópias de trabalho, não vão ao tablet
```

**O `--video` é obrigatório:** o menu principal do Stargus é feito dos vídeos animados (`videos/mainmenu/*.gif`) e,
sem eles, o jogo fecha com a tela preta logo ao abrir (o tablet mostra a tela "faltam os arquivos" se a pasta `videos`
não estiver lá). Os vídeos viram GIF pelo **ffmpeg** + **ImageMagick** (`convert`); sem o ImageMagick, o
`ferramentas/convert-ffmpeg` desta pasta faz o mesmo só com o ffmpeg (ponha no PATH como `convert`). Os vídeos de
cinema (`.ogv`, ~100 MB) não são necessários: no tablet usamos só os GIFs do menu e dos retratos (~12 MB).

**Painel das raças:** o startool também usa o ImageMagick para recortar o painel de baixo de cada raça
(`graphics/ui/?console_left/middle/right.png`). Sem ele, os recortes faltam e a partida fechava ao carregar
("Can't load the graphic 'ui/tconsole_left.png'"). Desde a REV 3 o tablet gera os recortes que faltarem na primeira
abertura (`starcraft-dados --consoles`, só cria, não troca nada), então não precisa refazer a conversão.

Os sons são convertidos para Ogg pelo **ffmpeg** (precisa estar instalado, com libvorbis). Sem ffmpeg, cada som
falha (`ConvertWav ... nok`) e quase nada toca. Sem poder instalar o ffmpeg, use os utilitários desta pasta
(`ferramentas/`): compile o `wav2ogg.c` (libvorbis) e ponha o `ffmpeg-wav2ogg` como `ffmpeg` no PATH (instruções
no próprio script). Foi assim que convertemos no notebook: 2.829 itens ok, 4 falhas (sons que não existem no MPQ).

**Windows (ou Linux sem compilar)**

Baixe o instalador do Stargus para Windows (ou a AppImage para Linux) em
<https://github.com/Wargus/stargus/releases/tag/master-builds> e abra. Na primeira vez ele pede o CD ou a pasta do
StarCraft e extrai sozinho para `Documentos\Stratagus\data.Stargus` (Windows) ou
`~/.local/share/stratagus/data.Stargus` (Linux). Essa pasta é a que vai para o tablet. Atenção: o `master-builds`
muda com o tempo; se a versão for muito diferente da do tablet, o jogo pode não abrir (aí use o caminho do Linux).

### 3. Copiar para o tablet

Copie **o conteúdo** da pasta convertida (`StarCraft-tablet/` ou `data.Stargus/`) para `Jogos/StarCraft` no cartão:
pelo **Arquivos** do tablet (NAS ou pendrive), tirando o cartão e copiando no PC, ou por rede
(`scp -r StarCraft-tablet/. root@IP-do-tablet:/mnt/cartao/Jogos/StarCraft/`). Depois toque em **Procurar de novo**
(ou abra o app outra vez).

## Controles no toque

| Gesto | Ação |
|---|---|
| Tocar | clique (selecionar unidade, botões do painel) |
| **Segurar o dedo parado ~0,5 s** | **botão direito**: mover, atacar, coletar (patch 0001) |
| Arrastar | caixa de seleção (várias unidades) |
| Tocar no **minimapa** | levar a câmera até lá (rolar pela borda foi desligado: o ponteiro fica onde o dedo saiu e a tela rolaria sozinha) |
| Botões do painel (Mover, Atacar…) | também funcionam só com toques: botão → toque no alvo |

O teclado virtual fecha ao abrir o jogo. Em retrato, a tela vira para paisagem durante o jogo e volta depois.

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Partida avulsa (teste automatizado `starcraft-dentro.sh`, 21/12/2026)

`scripts/testes/jogos/starcraft-dentro.sh` (no tablet): abrir → Single Player → Skirmish → Start → partida carregada →
selecionar / minimapa / mover → MENU → Save Game (nome de teste) → End Mission → Exit Program; core, OOM, GPU.

| Medida | Resultado |
|---|---|
| Resultado | **17/17** (três rodadas, 22/12) |
| Carregar a partida | ~1,5 min (tela parada) |
| RAM | pico de ~390 MB de VmRSS; ~360 MB jogando; usa ~85 MB de swap |
| Velocidade | ~5,5 ciclos de jogo/s (normal: 19), ~30%; com a névoa "enhanced" do Stargus era ~1/s |
| CPU na partida | 80–100% (tempo real; o Stratagus desenha em software) |

O lançador troca a névoa do Stargus pela "fast" (por ladrilho, como no jogo original): a "enhanced" faz desfoque e
interpolação bilinear em software a cada quadro e, no A13, tomava quase toda a CPU (amostras com gdbserver).

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu | 4,7 s (menu animado) |
| RAM do jogo (VmRSS) | 65 MB no menu |
| CPU no menu | 91–93%; o Stratagus acusa 99% de quadros atrasados — jogável devagar |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | menu, toque, volta ao lançador e sem core em ambas as aberturas |
| Corrigido pelo teste | **fechava com tela preta**: os dados tinham sido extraídos sem `--video` e o menu do Stargus é feito dos vídeos (`videos/mainmenu/*.gif`); refeita a conversão com vídeos (12 MB, sem os `.ogv` de cinema) e o lançador passou a tratar a falta deles como "faltam os arquivos" |


| Ponto | O que se sabe | Situação |
|---|---|---|
| Resolução | 800×480 (o jogo original é 640×480; a interface do Stargus se ajusta à largura) | a confirmar no tablet |
| Processador | motor em C++ com 1 núcleo; sem OpenMP; o Stratagus original rodava em PCs de 200–300 MHz | a confirmar no tablet |
| Memória | carga dinâmica (gráficos sob demanda); dados de 130 MB no cartão | a confirmar no tablet (medir com o Monitor) |
| Mapas grandes / muitas unidades | ponto mais provável de lentidão | a confirmar no tablet |
| Som | Ogg pelo SDL_mixer (tremor) | a confirmar no tablet |
| Toque | segurar = direito (0001); seleção por caixa | a confirmar no tablet |

---

## Summary (English)

**StarCraft** app for the Brisa OS store (Ainol Novo 7 tablet, Allwinner A13), running the original 1998 StarCraft
on the free **Stratagus** engine with the free **Stargus** scripts (GPL-2). Game data is **not** included: convert
your own CD/installation on a PC with Stargus' `startool` (build it from the pinned commit on Linux, or use the
Stargus Windows installer/AppImage, which extracts to `Documents\Stratagus\data.Stargus`), then copy the result
(~130 MB: `extracted`, `graphics/`, `sounds/`, `maps/`, `campaigns/`, `luagen/`, `palette/`) to
`/mnt/cartao/Jogos/StarCraft` on the tablet. Remastered/free Battle.net (CASC) and Brood War are not supported.
Skirmish against the AI is playable; the campaign still has glitches. Touch: tap = click, **hold = right click**
(our patch 0001), drag = selection box, tap the minimap to scroll. Performance on the tablet: to be confirmed.
