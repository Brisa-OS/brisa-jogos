# Diablo no Brisa OS (DevilutionX)

App **Diablo** da Loja do Brisa OS, para o tablet Ainol Novo 7 (Allwinner A13). Ele roda o **Diablo** (Blizzard,
1996) e a expansão **Hellfire** (Synergistic/Sierra, 1997) com o **DevilutionX**, motor reconstruído a partir do
jogo original. O que está nesta pasta é nosso e livre: pacote do Buildroot, receita da Loja, lançador e tela de
ajuda. **Os arquivos do jogo não estão aqui e nunca vão estar**: cada pessoa usa os do próprio jogo.

| | |
|---|---|
| Motor | DevilutionX **1.5.5**: <https://github.com/diasurgical/DevilutionX> |
| Licença do motor | *Sustainable Use License 1.0* (código-fonte disponível; uso pessoal e não comercial) |
| Fonte usada | `devilutionx-src.tar.xz` oficial, sha256 `dfe7894dd4dfa5fd2375d708aaa6837eef3986ccac248345a7988059a507de6a` |
| Ícone | desenho próprio ("DX"), estilo dos ícones do Brisa (24/12: trocado; o ícone do DevilutionX tinha licença por arquivo pouco clara) |
| Modo | só um jogador (compilado com `NONET`: mais leve, sem rede) |

## O que você precisa ter

O jogo original, em uma destas versões:

| Versão | Serve? | Observação |
|---|---|---|
| **CD original** (PC, ou o CD híbrido PC/Mac) | ✅ | o `DIABDAT.MPQ` fica na raiz do CD |
| **GOG** (Diablo + Hellfire) | ✅ | o instalador da GOG traz o `DIABDAT.MPQ` e os `hellfire`/`hf*.mpq` |
| **Battle.net** (Diablo da Blizzard, 2019+) | ✅ | é a mesma versão da GOG; copie da pasta de instalação |
| **CD do Hellfire** | ➕ | só a expansão: precisa também do `DIABDAT.MPQ` do Diablo |
| Demonstração (shareware, `spawn.mpq`) | ⚠️ | o DevilutionX aceita, mas o lançador procura o `DIABDAT.MPQ` (não testado) |
| Diablo II, Diablo III, versões de console | ❌ | outros jogos |
| Versão só para Mac antigo (sem a parte PC do CD) | ❓ | o arquivo de dados do Mac também é MPQ, mas não testamos |

## Arquivos necessários

Na pasta **`Jogos/Diablo`** do cartão do tablet (`/mnt/cartao/Jogos/Diablo`), direto dentro dela (ou numa
subpasta, uma só):

| Arquivo | Tamanho | Para quê |
|---|---|---|
| `DIABDAT.MPQ` (ou `diabdat.mpq`) | ~517 MB | **obrigatório**: o Diablo |
| `hellfire.mpq` | ~65 MB | opcional: Hellfire |
| `hfmonk.mpq` | ~38 MB | opcional: Hellfire (classe Monge) |
| `hfmusic.mpq` | ~34 MB | opcional: Hellfire (músicas) |
| `hfvoice.mpq` | ~38 MB | opcional: Hellfire (vozes) |

Com os quatro do Hellfire, o jogo pergunta ao abrir se você quer **Diablo** ou **Hellfire**. Os jogos salvos e o
`diablo.ini` ficam no tablet, em `/root/.local/share/diasurgical/devilutionx/`.

## Passo a passo

### 1. Instalar o app

Abra a **Loja** no tablet → **Jogos** → **Diablo** → **Instalar**. Se abrir sem os arquivos, aparece a tela
*"Faltam os arquivos do jogo"*, que diz onde copiar e o quê. Ela cria a pasta `Jogos/Diablo` no cartão e tem os
botões **Procurar de novo**, **Abrir o Arquivos** e **Fechar**.

### 2. Tirar os arquivos do jogo

**Do CD (Linux):** coloque o CD (ou monte a imagem: `sudo mount -o loop Diablo.iso /mnt`) e copie o `DIABDAT.MPQ`
da raiz. Imagem `.iso`/`.toast` sem montar: `7z x Diablo.iso DIABDAT.MPQ`. Imagem do Mac compactada em
`.sit` (StuffIt): `unar arquivo.sit` (pacote `unar`) e depois o `7z x` acima.

**Do CD (Windows):** abra o CD no Explorador de Arquivos (ou clique duas vezes na `.iso`) e copie o
`DIABDAT.MPQ` da raiz.

**GOG (Windows):** depois de instalar, a pasta é `C:\GOG Games\Diablo` (ou a que você escolheu): copie
`DIABDAT.MPQ`, `hellfire.mpq`, `hfmonk.mpq`, `hfmusic.mpq` e `hfvoice.mpq`.
**GOG (Linux, sem instalar):** `innoextract setup_diablo_*.exe` (pacote `innoextract`) e copie os mesmos arquivos.

**CD do Hellfire:** os quatro `.mpq` do Hellfire ficam na raiz do CD.

### 3. Copiar para o tablet

* **Pelo cartão microSD:** com o cartão no computador, crie `Jogos/Diablo` na partição de dados e copie os
  arquivos para lá.
* **Pela rede (SSH):** `scp DIABDAT.MPQ hellfire.mpq hf*.mpq root@IP-DO-TABLET:/mnt/cartao/Jogos/Diablo/`
* **Pelo NAS:** abra o **Arquivos** no tablet, vá ao NAS e copie para *Cartão microSD › Jogos › Diablo*.

Depois toque em **Procurar de novo** (ou abra o Diablo pelo menu).

## Controles no toque

O DevilutionX desenha um **controle virtual** na tela durante o jogo:

* **direcional** à esquerda, **acima do painel** do jogo: andar; o botão **parar** fica à direita dele;
* **poções** (vida e mana) acima do direcional;
* botões à direita, acima do painel: **atacar/usar**, **pegar**, **magia** e **cancelar**;
* no alto, à direita: atalhos para Personagem, Missões, Inventário e Mapa;
* o **painel do Diablo** fica livre: Personagem, Missões, Mapa, Menu, Inventário e Feitiços funcionam ao toque
  (patch `0001-controle-acima-do-painel.patch`, 20/12/2026: antes o controle cobria esses botões);
* tocar nos menus e no inventário funciona como clicar.

O teclado virtual do sistema é fechado ao abrir o jogo, e em retrato a tela volta para paisagem durante o jogo.

## Configuração para o tablet

Na primeira vez, o lançador (`jogo-diablo`) escreve um `diablo.ini` próprio para o tablet:

* 800×480 em tela cheia, sem ampliação (`Upscale=0`), que é o modo mais leve;
* áudio a 22 050 Hz com buffer de 2048;
* sem o vídeo de abertura;
* idioma do sistema (`pt_BR` ou `en`).

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

- **Dentro do jogo (20/12, build 20261220-1618):** Personagem, Missões, Inventário e Feitiços abrem e fecham pelo painel com o controle acima dele (5/5).

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu pronto | 1,2 s / ~7 s (tela de escolha Diablo/Hellfire) |
| RAM do jogo (VmRSS) | 19–21 MB no menu |
| CPU no menu | ~85% (fogo animado) |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas; toque em "Entrar no Hellfire" responde |


| Item | O que se sabe | No tablet |
|---|---|---|
| Processador | o DevilutionX roda em portáteis MIPS de 1 GHz (RG350) e no Raspberry Pi Zero; o jogo original pedia um Pentium 60 | a confirmar |
| Memória | ~100–150 MB em jogo, segundo relatos de portáteis; o tablet tem ~384 MB livres | a confirmar |
| Tela | 800×480 nativo, sem escala (o jogo foi feito para 640×480; com 800×480 vê-se mais do mapa) | a confirmar |
| Som | SDL2 com áudio leve (22 kHz) | a confirmar |
| Toque | controle virtual nativo do DevilutionX via XInput2 multitoque | a confirmar |
| Carga do jogo | lê o `DIABDAT.MPQ` (517 MB) do cartão: a primeira entrada numa fase pode demorar | a confirmar |
| Hellfire | mesmos requisitos | a confirmar |

## Arquivos desta pasta

* `buildroot/package/devilutionx/0001-controle-acima-do-painel.patch`: controle virtual acima do painel (800×480).
* `buildroot/package/devilutionx/`: pacote do Buildroot (`devilutionx.mk`, `Config.in`, `.hash`, a tela
  `src/diablo-dados.c` e as traduções `idiomas/`).
* `loja/devilutionx.receita` e `loja/devilutionx/`: receita da Loja, ícone e o lançador `raiz/usr/bin/jogo-diablo`.
* `faltam-arquivos-800x480.png`: prévia da tela de ajuda.

---

## Summary (English)

**Diablo** app for the Brisa OS store (Ainol Novo 7, Allwinner A13). It runs Diablo (1996) and Hellfire with
**DevilutionX 1.5.5** (Sustainable Use License), built single-player (`NONET`). This folder holds only our free
parts: the Buildroot package, the store recipe, the launcher and a native "game files are missing" screen.
**Game data is never included.** You need `DIABDAT.MPQ` from the original CD, GOG or Battle.net release (plus
`hellfire.mpq`, `hfmonk.mpq`, `hfmusic.mpq` and `hfvoice.mpq` for Hellfire), copied to `/mnt/cartao/Jogos/Diablo`
on the tablet's microSD card. On-screen touch controls are DevilutionX's native virtual gamepad. Performance on the
1 GHz single-core A13 with 462 MB of RAM is still to be confirmed on the device.
