# Dune II no Brisa OS (OpenDUNE)

App **Dune II** da Loja do Brisa OS, para o tablet Ainol Novo 7 (Allwinner A13). Roda o **Dune II: The Building of a
Dynasty** (Westwood, 1992), o pai da estratégia em tempo real, com o **OpenDUNE**, uma reconstrução livre do motor
original. O que está nesta pasta é nosso e livre: pacote do Buildroot, patch, receita da Loja, lançador, ícone e a
tela de ajuda. **Os arquivos do jogo não estão aqui e nunca vão estar**: cada pessoa usa os do próprio jogo.

| | |
|---|---|
| Motor | OpenDUNE, commit `5b3905d` (28/11/2026, posterior à versão 0.9): <https://github.com/OpenDUNE/OpenDUNE> |
| Licença do motor | GPL-2.0 |
| Fonte usada | arquivo do GitHub do commit, sha256 `4c4f130151359efe7fb4265e6fd9fd36b18e66a2d8dfce6b7cd4911afa9f4655` |
| Patch nosso | `0001`: tela cheia sem trocar o modo de vídeo (`SDL_WINDOW_FULLSCREEN_DESKTOP`) |
| Ícone | desenho próprio (dunas e verme da areia), estilo dos ícones do Brisa |
| Som | efeitos e vozes pelo SDL2; **sem música** (o Dune II toca MIDI; precisaria do FluidSynth + banco de sons, pesado no A13) |

## O que você precisa ter

O Dune II **versão 1.07** para DOS. O jogo não é vendido hoje (nem na GOG nem na Steam); vale o disquete/CD que
você tem ou a cópia que você já instalou.

| Versão | Serve? | Observação |
|---|---|---|
| **1.07 EU** (inglês, francês, alemão) | ✅ | a única em que o OpenDUNE fala francês/alemão (no Brisa usamos inglês) |
| **1.07 HitSquad** (relançamento barato, CD) | ✅ | |
| **1.07 US** (Virgin, 1993) | ✅ | **testado** (no notebook): `dune2.exe` de 367.760 bytes, `english.pak` de 89.218 |
| 1.0 / 1.1 (primeiras de 1992) | ❌ | arquivos diferentes; o OpenDUNE não abre. Sinal: `english.pak` de ~50 KB |
| Instalador ainda compactado (`hdinst.exe` + `dune2.rnc`) | ⚠️ | instale primeiro no DOSBox (ver abaixo) e copie a pasta instalada |
| Dune (1992, Cryo, aventura), Dune 2000, Emperor | ❌ | outros jogos |

Como saber a versão: no menu do jogo original aparece **V1.07** no canto de baixo à direita.

## Arquivos necessários

Na pasta **`Jogos/Dune2`** do cartão do tablet (`/mnt/cartao/Jogos/Dune2`), direto dentro dela (ou numa subpasta,
uma só). Maiúsculas ou minúsculas, tanto faz:

| Arquivo | Tamanho (1.07 US) | Para quê |
|---|---|---|
| `DUNE2.EXE` | 368 KB | **obrigatório** (o OpenDUNE lê textos e tabelas de dentro dele) |
| `DUNE.PAK`, `SCENARIO.PAK`, `ENGLISH.PAK` | 405 + 317 + 89 KB | **obrigatórios** |
| `ATRE.PAK`, `HARK.PAK`, `ORDOS.PAK`, `MERC.PAK` | ~1,4 MB | casas (mentats, vozes) |
| `SOUND.PAK`, `VOC.PAK`, `INTRO.PAK`, `INTROVOC.PAK`, `MENTAT.PAK`, `FINALE.PAK` | ~5 MB | sons, abertura, briefings, final |

Total: ~7,5 MB. Não copie `SETUP.EXE`, `*.DIP`, `WAVESET.*` nem treinadores (`TRNR.*`): não servem para nada aqui.
Os jogos salvos ficam no tablet, em `/root/.config/opendune/save/`.

## Passo a passo

### 1. Instalar o app

Abra a **Loja** no tablet → **Jogos** → **Dune II** → **Instalar**. Se abrir sem os arquivos, aparece a tela
*"Faltam os arquivos do jogo"* (imagem `faltam-arquivos-800x480.png`), que diz onde copiar e o quê. Ela cria a pasta
`Jogos/Dune2` no cartão e tem os botões **Procurar de novo**, **Abrir o Arquivos** e **Fechar**.

### 2. Tirar os arquivos do jogo

**De um `.zip` (Linux):** `unzip -L -j "Dune II….zip" -d Dune2 -x 'trnr.*' 'setup.exe' '*.dip' 'waveset.*'`
(`-L` deixa tudo em minúsculas; `-j` ignora subpastas).

**De um `.zip` (Windows):** botão direito → *Extrair tudo…*; fique só com `DUNE2.EXE` e os `.PAK`.

**Do CD (Linux):** coloque o CD (ou monte a imagem: `sudo mount -o loop Dune2.iso /mnt`) e copie `DUNE2.EXE` e
`*.PAK` da pasta do jogo. Imagem sem montar: `7z x Dune2.iso` e procure a pasta com os `.PAK`.

**Do CD (Windows):** abra o CD no Explorador de Arquivos (ou clique duas vezes na `.iso`) e copie `DUNE2.EXE` e os `.PAK`.

**Disquetes / instalador compactado (`hdinst.exe`, `dune2.rnc`):** os arquivos só existem depois de instalar.
No DOSBox do notebook (ou no **DOSBox** do próprio tablet, pela Loja): `mount c ~/dos`, `mount a /caminho/dos/disquetes -t floppy`
(ou `mount d` no CD), `a:` / `d:`, `install` (ou `hdinst`). Depois copie a pasta `C:\DUNE2` instalada.

### 3. Levar para o tablet

Qualquer um destes caminhos, para dentro de **Cartão › Jogos › Dune2**:

- **Pelo NAS/rede:** deixe a pasta numa pasta compartilhada e, no tablet, abra o **Arquivos** → **NAS** → copie
  para *Cartão microSD › Jogos › Dune2*;
- **Pelo microSD:** desligue o tablet, tire o cartão, coloque no leitor do computador e copie para `Jogos/Dune2`
  (no Windows o cartão do tablet é ext4: use o caminho do NAS);
- **Por SSH** (Linux): `scp -r Dune2/* root@<ip-do-tablet>:/mnt/cartao/Jogos/Dune2/`.

Depois toque em **Procurar de novo** na tela de ajuda (ou abra o app de novo).

## Controles no toque

O Dune II original foi feito para **um botão do mouse só**, então o toque funciona como no jogo:

- **tocar numa unidade/construção** = selecionar; **tocar no mapa** com uma unidade selecionada = a ordem padrão
  (mover/atacar); os botões da lateral (**Attack, Move, Retreat, Guard**, construir, vender…) = tocar neles e depois no alvo;
- **rolar o mapa:** tocar no **radar** (minimapa) leva a vista para aquele ponto; também rola encostando nas bordas;
- **construir:** tocar no ícone da construção (Construction Yard) quando estiver pronta e depois no local;
- **menu/sair:** botão **Options** no alto da tela (salvar, carregar, sair);
- o teclado virtual fecha sozinho ao abrir o jogo; em retrato, a tela vira para paisagem durante o jogo e volta depois.

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / tela pronta | 1,2–2,3 s / ~6 s |
| RAM do jogo (VmRSS) | 16 MB |
| CPU | ~10% (o mais leve dos jogos) |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas |
| Corrigido pelo teste | na 1ª abertura o jogo obrigava a ver a introdução inteira (~3 min, sem pular, como no original): o `jogo-dune2` cria o `ONETIME.DAT` e um toque pula a introdução já na 1ª vez |


| Item | Medido / esperado | Situação |
|---|---|---|
| Memória | ~82 MB de pico no notebook (x86-64, com bibliotecas do PC); no ARM, esperado **30–50 MB** | a confirmar no tablet |
| Processador | o jogo original pedia um 386/486; o OpenDUNE limita a **30 quadros/s** no tablet (`framerate=30`) | a confirmar no tablet |
| Tela | 320×200 escalada pelo SDL (GPU) para **768×480** (barras finas nas laterais), pixels "duros" (`nearest`) | a confirmar no tablet |
| Toque | um botão só, alvos pequenos (os botões da lateral têm ~30 px na tela do tablet) | a confirmar no tablet |
| Som | efeitos e vozes; sem música | a confirmar no tablet |
| Dados | US 1.07 do NAS do Alan abriram no notebook (menu, sem erro de arquivos) | ✅ no notebook |

---

## Summary (English)

**Dune II** app for Brisa OS (Ainol Novo 7 tablet, Allwinner A13), running *Dune II: The Building of a Dynasty*
(Westwood, 1992) on **OpenDUNE** (GPL-2.0, commit `5b3905d`) with our patch for desktop fullscreen. This folder holds
only our free files (Buildroot package, patch, store recipe, launcher, icon, help screen). **Game data is not
included**: you need your own **version 1.07** (EU, HitSquad or US; 1.0/1.1 do not work). Copy `DUNE2.EXE` and all
`.PAK` files (~7.5 MB) to `/mnt/cartao/Jogos/Dune2` on the tablet (via the Files app from a NAS share, the microSD
card or `scp`). Touch works like the original one-button mouse: tap to select, tap the map to give the default
order, use the side buttons and the radar to scroll. Sound effects and voices work; no music. Performance on the
1 GHz A13 is still to be confirmed on the device.
