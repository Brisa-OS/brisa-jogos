# Theme Hospital no Brisa OS (CorsixTH)

**Theme Hospital** (Bullfrog, 1997) no tablet **Ainol Novo 7 Rainbow** (Allwinner A13) com o Brisa OS, rodando
pelo **CorsixTH**, um motor livre que refaz o jogo do zero. O motor e as adaptações para toque são livres e
estão aqui. **Os arquivos do jogo original (gráficos, sons, fases) não estão aqui nem na Loja:** você precisa ter
o jogo e copiar os arquivos dele para o tablet.

| | |
|---|---|
| Motor | CorsixTH **0.70.3**, licença **MIT**: <https://github.com/CorsixTH/CorsixTH> (<https://corsixth.com>) |
| App na Loja do Brisa | **Theme Hospital** (categoria Jogos; receita `corsixth`) |
| Pasta dos arquivos no tablet | **`/mnt/cartao/Jogos/ThemeHospital`** (no Arquivos: *Cartão microSD › Jogos › ThemeHospital*) |
| Nossas adaptações | arrastar o mapa com um dedo, tela "faltam os arquivos" nativa, configuração para 800×480, lançador |

## O que você precisa ter

O jogo **Theme Hospital para PC** (DOS/Windows, 1997), em qualquer idioma (o CorsixTH tem tradução própria para
português do Brasil). Servem:

- **GOG** (versão digital vendida hoje; Windows, com DOSBox embutido);
- **CD original** de PC (DOS/Windows 95), inteiro ou como imagem **.iso**;
- **EA App / Origin** (antiga versão digital da EA);
- uma cópia já instalada de um PC antigo (a pasta do jogo, por exemplo `C:\HOSP` ou `C:\THEMEHOS`).

Não servem:

- a versão de **PlayStation** (formatos diferentes);
- a versão de **Mac** e a **demo**: o CorsixTH reconhece a demo em parte (só a 1ª fase); *a confirmar no tablet*.

Até onde sabemos, o jogo não é vendido no Steam.

## Arquivos e pastas necessários

A pasta do jogo que tem, **diretamente dentro dela**, estas três pastas (maiúsculas ou minúsculas, tanto faz):

| Pasta | Obrigatória? | O que é |
|---|---|---|
| `DATA` | **sim** | gráficos, textos originais |
| `LEVELS` | **sim** | fases da campanha |
| `QDATA` | **sim** | dados das salas, doenças, equipamentos |
| `SOUND` (com `SOUND\DATA\SOUND-0.DAT`) | recomendada | efeitos e locutor; sem ela o jogo fica mudo |
| `SOUND\MIDI` (`*.XMI`) | opcional | música (vem desligada no tablet, ver abaixo) |
| `DATAM`, `QDATAM`, `THWIN`, `SAVE` | opcionais | o CorsixTH não precisa, mas copiar junto não atrapalha |
| `ANIMS`, `INTRO` (`*.SMK`) | dispensáveis | vídeos: o nosso CorsixTH é compilado **sem vídeos** |

O mais simples é copiar **a pasta inteira** do jogo (de 14 MB a uns 200 MB, conforme a versão). O lançador também
aceita a pasta do jogo **uma pasta abaixo** de `ThemeHospital` (ex.: `ThemeHospital/HOSP/DATA`) e um **`.iso`** do CD
dentro de `ThemeHospital`.

> **Atenção:** algumas cópias "compactas" que circulam (ex.: coleções de jogos de DOS) vêm sem o `SOUND-0.DAT`: o jogo
> roda, mas sem efeitos sonoros nem locutor.

## Passo a passo

### 1. Pegar a pasta do jogo no computador

**GOG**
- *Windows:* instale pelo instalador da GOG (ou pelo GOG Galaxy). A pasta fica em `C:\GOG Games\Theme Hospital` ou
  `C:\Program Files (x86)\GOG Galaxy\Games\Theme Hospital`. Dentro dela, procure a pasta que tem `DATA`, `LEVELS` e
  `QDATA` (pode ser a própria ou uma subpasta).
- *Linux:* extraia o instalador sem instalar: `innoextract -d th setup_theme_hospital_*.exe` (pacote `innoextract`).
  Os arquivos ficam em `th/` (às vezes em `th/app/`); procure a pasta que tem `DATA`, `LEVELS` e `QDATA`.

**CD original**
- *Copiar:* copie todo o conteúdo do CD para uma pasta (no Windows, pelo Explorador; no Linux,
  `cp -r /media/$USER/<CD>/. th/`).
- *Ou gerar uma imagem .iso:* no Linux, `dd if=/dev/sr0 of=themehospital.iso bs=2048`; no Windows, com um programa
  de imagens de disco (ex.: ImgBurn → "Create image file from disc"). O CorsixTH lê o `.iso` direto.

**EA App / Origin**
- A pasta fica em `...\Origin Games\Theme Hospital\data\Game` (ou equivalente na EA App).

**Cópia de um PC antigo**
- Use a pasta do jogo como está (a que tem `HOSPITAL.EXE`, `DATA`, `LEVELS`, `QDATA`).

### 2. Levar para o tablet

O destino é **Cartão microSD › Jogos › ThemeHospital** (`/mnt/cartao/Jogos/ThemeHospital`). Essa pasta é criada
sozinha na primeira vez que você abre o jogo no tablet.

- **Pelo NAS (Windows ou Linux):**
  1. Copie a pasta para o NAS.
  2. No tablet, abra **Arquivos → NAS**, segure a pasta e escolha **Copiar**.
  3. Vá em **Cartão microSD › Jogos › ThemeHospital** e escolha **Colar**.
- **Por pendrive (cabo OTG):** o mesmo caminho, pelo **Arquivos → Pendrive**.
- **Pelo cartão no computador (só Linux):**
  1. A partição de dados do cartão é **ext4**, que o Windows não lê. No Linux, monte a 3ª partição.
  2. Copie com `sudo cp -r <pasta-do-jogo>/. /media/$USER/<cartao>/Jogos/ThemeHospital/`.
- **Por SSH (avançado):** `scp -r <pasta-do-jogo>/. root@<ip-do-tablet>:/mnt/cartao/Jogos/ThemeHospital/`

Copie o **conteúdo** da pasta do jogo para dentro de `ThemeHospital`, de modo que fique
`ThemeHospital/DATA`, `ThemeHospital/LEVELS`, `ThemeHospital/QDATA`… Uma pasta a mais no meio também funciona.

### 3. Instalar o app e jogar

1. No tablet, abra a **Loja → Jogos → Theme Hospital → Instalar**.
2. Toque no ícone **Theme Hospital** (menu iniciar → Jogos).
   - **Se faltar algo:** abre a tela **"Faltam os arquivos do jogo"**, que mostra onde copiar e o quê. Ela tem três
     botões:
     - **Abrir o Arquivos:** abre direto na pasta;
     - **Procurar de novo:** depois de copiar, abre o jogo se encontrar os arquivos; se não, avisa o que conferir;
     - **Fechar.**
   - **Com os arquivos no lugar:** o jogo abre em tela cheia (800×480), em português (ou inglês, se o sistema estiver
     em inglês), sem os vídeos de abertura.

## Controles no toque

| Gesto | No jogo |
|---|---|
| Tocar | clique (botões, menus, escolher, construir) |
| **Arrastar com um dedo** no mapa | rola o mapa (com inércia). Não vale quando a ferramenta de construir sala, pôr objeto ou contratar está aberta: aí o arrasto é da ferramenta |
| Dois dedos (pinça) | zoom, só depois de abrir/fechar ~30 px (um dedo nunca dá zoom). O zoom não afasta além do normal (1): mais longe o tablet não dá conta e o jogo "trava". Dois dedos arrastando rolam o mapa. Sem zoom pela pinça enquanto se põe objeto, funcionário ou se constrói sala |
| **Tocar com dois dedos** juntos e soltar logo | **cancelar**: tira do cursor o objeto ou o funcionário que estava sendo posto (como o botão direito/Esc do jogo original); sem nada pendente, Esc (fecha a janela de cima) |
| **Segurar** o dedo | botão direito (girar o objeto que está sendo posto) |
| Soltar o dedo depois de dois dedos | não clica (não põe objeto nem aperta botão por engano) |
| Borda da tela | não rola o mapa: a rolagem pela borda vem desligada, porque o ponteiro fica onde o dedo soltou |

O teclado virtual é fechado ao abrir o jogo. Em **retrato**, a tela vira para paisagem durante o jogo e volta ao sair.

## Configuração inicial

O arquivo `~/.config/CorsixTH/config.txt` é gravado uma vez pelo lançador `jogo-hospital`. Depois disso você pode
mudar tudo pelas opções do próprio jogo.

| Opção | Valor |
|---|---|
| Tela | `fullscreen = true`, `width = 800`, `height = 480` |
| Idioma | `language = pt_br` (ou `en`, conforme o idioma do sistema; atualizado a cada abertura) |
| Música | `play_music = false`: a música é MIDI tocada por software, pesada para o processador de 1 GHz. Os efeitos e o locutor ficam ligados |
| Desligados | vídeos, abertura, demonstração automática e procura de atualização |
| Toque | `prevent_edge_scrolling = true`, `capture_mouse = false` |
| Fonte para os acentos | DejaVu Sans do sistema |

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

- **Dentro do jogo (20/12, build 20261220-1618, REV 4):** 8/8. Nível em 8 s; zoom mínimo 1,0; pinça 1→4; deriva de 20 px e dedo-fantasma sem zoom e com botão solto; planta cancelada com 2 dedos; objeto posto. A REV 3 congelava o tempo dentro da partida (o evento do toque com 2 dedos tinha o mesmo número do tick do jogo); corrigido na REV 4.

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu pronto | 1,2 s / ~7 s |
| RAM do jogo (VmRSS) | 35 MB |
| CPU no menu | ~85% (o CorsixTH desenha a cada 18 ms, mesmo parado) |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas (pacote da Loja); um toque muito rápido (~90 ms) num botão às vezes não pega: segure um instante |
| Corrigido pelo teste | **1º início quebrava** (tela preta, `app.lua:589: cannot open`): aberto pelo lançador o diretório atual é `/` e o CorsixTH procurava música em `lfs.dir("")`; o `jogo-hospital` agora roda na pasta de configuração. Aviso de "arquivos corrompidos" (vídeos `.SMK` de 1 kB das cópias sem vídeo) não aparece mais com `movies = false` (patch `0002`) |
| Conhecido | sem efeitos sonoros se a cópia não tiver `SOUND/DATA/Sound-0.dat` (a cópia de DOS sem o CD não tem; a do GOG/Steam tem): copie a pasta `SOUND` inteira do CD/GOG |


| Item | Situação |
|---|---|
| Processador | Cortex-A8 de 1 núcleo a 1 GHz. A lógica do jogo é toda em Lua: usamos o **Lua 5.4** (interpretado). O **LuaJIT** seria bem mais rápido, mas compilar para ARM de 32 bits exige `gcc-multilib` na máquina de build; fica como a 1ª melhoria se o jogo ficar lento |
| Memória | o motor é leve (o CorsixTH roda em 640×480 desde PCs antigos); 462 MB, com ~384 MB livres com a interface. Consumo real **a confirmar no tablet** |
| Gráficos | SDL2 com X11; o jogo desenha em 2D (sprites), sem exigir a GPU |
| Tempo até o menu | *a confirmar no tablet* |
| Hospital pequeno/médio | *a confirmar no tablet* |
| Hospital grande (muita gente) | provável lentidão (cada paciente é lógica em Lua); *a confirmar no tablet* |
| Som | efeitos e locutor: *a confirmar no tablet*; música desligada por padrão |
| Toque | arrastar com um dedo, pinça e segurar = botão direito: *a confirmar no tablet* |

No notebook (x86) só foram conferidos a busca da pasta com uma cópia real do jogo, a sintaxe do patch em Lua e a
tela "faltam os arquivos" (prévias em `docs/previas/theme-hospital/` do brisa-os). O jogo em si ainda não rodou no
tablet.

## O que há neste diretório (tudo livre, nada do jogo original)

| Caminho no projeto | O que é |
|---|---|
| `buildroot-ext/package/corsixth/corsixth.mk`, `Config.in`, `corsixth.hash` | pacote Buildroot do CorsixTH 0.70.3 (Lua 5.4, sem vídeos, sem MIDI por dispositivo, sem atualização) |
| `buildroot-ext/package/corsixth/0001-toque-arrastar-o-mapa-com-um-dedo.patch` | patch em Lua (`game_ui.lua`): arrastar o mapa com um dedo |
| `buildroot-ext/package/corsixth/0002-sem-videos-nao-acusa-smk.patch` | cópia sem vídeos não acusa os .SMK |
| `buildroot-ext/package/corsixth/0003-zoom-minimo.patch` | zoom não afasta além de 1 (com o mapa inteiro, o A13 caía para ~5 passos/s) |
| `buildroot-ext/package/corsixth/0004-toque-dedo-fantasma-pinca-e-cancelar.patch` | o toque vira mouse no C (dedo-fantasma descartado, soltar garantido), pinça com limiar, dois dedos = cancelar |
| `buildroot-ext/package/corsixth/src/hospital-dados.c`, `idiomas/en.txt` | tela nativa "faltam os arquivos" (C + cairo, `estacao.h`) |
| `buildroot-ext/loja/receitas/corsixth.receita`, `corsixth/icone.png` | receita da Loja e ícone (logo do CorsixTH, MIT) |
| `buildroot-ext/loja/receitas/corsixth/raiz/usr/bin/jogo-hospital` | lançador: procura os arquivos, configura e abre |

O trecho para o `scripts/github/repos.conf` (repositório `brisa-jogos`) está em `repos.conf.trecho`.

---

## Summary (English)

**Theme Hospital** (Bullfrog, 1997) on the Ainol Novo 7 Rainbow tablet (Allwinner A13) running Brisa OS, through
**CorsixTH 0.70.3** (MIT, <https://github.com/CorsixTH/CorsixTH>), a free reimplementation of the engine.

- **Not included:** the original game data. You need the PC game (GOG, original CD or `.iso`, EA App/Origin, or an
  existing install). The PlayStation version does not work.
- **Required:** the game folder with `DATA`, `LEVELS` and `QDATA`, plus `SOUND` for sound effects (some trimmed copies
  lack `SOUND-0.DAT`).
- **Install:**
  1. Copy the folder's contents to `/mnt/cartao/Jogos/ThemeHospital` on the tablet's microSD card (via the Files app
     from the NAS or a USB stick, by mounting the ext4 card on Linux, or by `scp`).
  2. Install **Theme Hospital** from the Brisa Store.
  3. If the files are missing, a native screen explains where to copy them.
- **Touch:** tap = click; one-finger drag scrolls the map; pinch zooms (≥ ~30 px, never below zoom 1); two-finger tap = cancel (drop the object/staff from the cursor); hold = right button (rotate).
- **Build and setup:** built with Lua 5.4, no movies (needs FFmpeg ≥ 5.1), music off by default (software MIDI is heavy
  on a 1 GHz Cortex-A8).
- **Performance on the tablet:** to be confirmed.
- **This folder:** only free material (Buildroot package, touch patch, launcher, native screen, store recipe, icon).
