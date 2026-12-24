# Heroes III no Brisa OS (VCMI)

App da loja **"Heroes III"** (receita `vcmi`): o *Heroes of Might and Magic III* (New World Computing/3DO, 1999)
rodando no tablet Ainol Novo 7 (Allwinner A13) pelo **VCMI**, um motor livre que reimplementa o jogo.

- Motor: **VCMI 1.7.5** — <https://vcmi.eu> · <https://github.com/vcmi/vcmi> · licença **GPL-2.0 ou posterior**.
- Junto: FuzzyLite (submódulo do VCMI, commit `13b3122f`, licença GPL-3/comercial do projeto FuzzyLite), usado pela IA.
- **O que é nosso** (nesta pasta): o pacote do Buildroot (`buildroot/package/vcmi`: `vcmi.mk`, `Config.in`, `vcmi.hash`,
  a tela `heroes3-dados` e o catálogo de idioma), a receita da loja (`loja/vcmi.receita`), o lançador
  (`loja/vcmi/raiz/usr/bin/jogo-heroes3`) e o ícone (o logotipo do próprio VCMI, `clientapp/icons` do repositório do VCMI, GPL-2.0 ou posterior; créditos em `CREDITOS.md`).
- **O que NÃO está aqui nem na loja:** os arquivos do jogo original (gráficos, sons, mapas, músicas). Eles são da
  Ubisoft (dona da marca) e cada pessoa usa a sua cópia.

## O que você precisa ter

**Onde comprar:** [Heroes of Might and Magic 3: Complete, na GOG](https://www.gog.com/en/game/heroes_of_might_and_magic_3_complete_edition) — sem DRM: baixe os
"Offline backup game installers" para Windows (o `setup_…exe` e o `setup_…-1.bin`; não precisa do GOG Galaxy nem de Windows).

| Edição | Serve? | Observação |
|---|---|---|
| **Heroes III Complete** (GOG — "Heroes of Might and Magic 3: Complete") | ✅ **recomendada** | inclui Restoration of Erathia + Armageddon's Blade + Shadow of Death |
| **Heroes III Complete** em CD (Windows) | ✅ | |
| **Shadow of Death** em CD (Windows) | ✅ | já traz o Armageddon's Blade |
| **HD Edition** (Steam, Ubisoft, 2015) | ❌ | não tem os arquivos do Armageddon's Blade (`H3ab_*.lod`); o VCMI recusa |
| Restoration of Erathia sozinho / Armageddon's Blade sozinho | ❌ | o VCMI exige o SoD ou o Complete |
| Versão de Linux da Loki | ❌ | formato diferente |
| CD de Mac (Complete, 3DO) | ⚠️ na prática não | os dados estão dentro de um instalador *Installer VISE* (Mac OS clássico), sem extrator livre confiável; só instalando num Mac antigo/emulador e copiando os arquivos depois |

## Arquivos necessários

Uma pasta com **três subpastas**, copiadas de uma instalação do jogo (maiúsculas ou minúsculas tanto faz):

```
Heroes3/
├── Data/     H3bitmap.lod, H3sprite.lod, H3ab_bmp.lod, H3ab_spr.lod   (obrigatórios: gráficos e textos)
│             Heroes3.snd, H3ab_ahd.snd                                 (sons)
│             VIDEO.VID, H3ab_ahd.vid, Heroes3.vid…                     (vídeos: o app roda sem vídeo, mas copie igual)
├── Maps/     *.h3m (mapas) e *.h3c (campanhas)
└── Mp3/      *.mp3 (músicas)
```

O lançador só aceita a pasta se a `Data` tiver o **`H3ab_bmp.lod`** (é o sinal de SoD/Complete).
Tamanho típico: cerca de 0,5–1 GB (*a confirmar com a cópia do Alan*).

## Passo a passo

### 1. Instalar o app

No tablet: **Loja › Jogos › Heroes III › Instalar**. Ao abrir sem os arquivos, aparece a tela
**"Faltam os arquivos do jogo"** dizendo onde copiar (Cartão microSD › Jogos › Heroes3) e o quê, com os botões
*Procurar de novo*, *Abrir o Arquivos* e *Fechar*. A pasta `Jogos/Heroes3` já fica criada no cartão.

### 2. Conseguir as pastas Data, Maps e Mp3

**GOG, no Windows:** instale normalmente pelo instalador da GOG (ou GOG Galaxy). Copie `Data`, `Maps` e `MP3` de
`C:\GOG Games\HoMM 3 Complete\` (ou da pasta escolhida na instalação).

**GOG, no Linux (sem Wine):** extraia o instalador com o **innoextract** (≥ 1.8; no Debian/Ubuntu/Pop!_OS:
`sudo apt install innoextract`):

```sh
mkdir h3 && cd h3
innoextract -e ../setup_heroes_of_might_and_magic_3_complete_*.exe   # o .bin ao lado do .exe também precisa estar lá
ls           # → data  maps  mp3 … (na versão 4.0 (3.2) da GOG, direto na pasta atual)
```

As pastas saem em minúsculas (`data`, `maps`, `mp3`), às vezes dentro de `app/`. Renomeie para `Data`, `Maps` e `Mp3`.
**Não precisa do `video.vid` (600 MB)** nem do `h3ab_ahd.vid`: o VCMI da Brisa é compilado sem vídeos — pode
apagá-los para economizar espaço no cartão (ficam ~340 MB: Data 260 MB, Mp3 76 MB, Maps 5 MB).
Testado (20/12) com `setup_heroes_of_might_and_magic_3_complete_4.0_(3.2)_gog_0.1_(77075).exe` + `-1.bin`.

**CD (Complete ou Shadow of Death), no Windows:** instale com a opção **completa** e copie `Data`, `Maps` e `MP3` da
pasta instalada (ex.: `C:\Program Files (x86)\3DO\Heroes 3 Complete\`). Se faltar algum arquivo da lista acima
(instalação mínima deixa sons, vídeos e músicas no CD), copie-o das pastas `Data` e `MP3` do próprio CD.

**CD no Linux:** instale com o Wine (`wine /media/cdrom/Setup.exe`, opção completa) e copie de
`~/.wine/drive_c/Program Files/3DO/…`; complete com os arquivos do CD como acima.

**Imagem `.iso` do CD:** no Windows, dois cliques montam a imagem como uma unidade; no Linux, o gerenciador de
arquivos abre a `.iso` (ou `udisksctl loop-setup -f imagem.iso`). Depois siga como no CD.

**Steam:** a única versão à venda é a HD Edition, que **não serve** (ver a tabela). Use a da GOG.

### 3. Levar para o tablet

O cartão do tablet é **ext4** (o Windows não lê direto). Três jeitos:

1. **Pelo NAS (mais simples):** copie a pasta `Heroes3` (com Data, Maps e Mp3 dentro) para o NAS. No tablet, abra o
   **Arquivos › NAS**, toque e segure na pasta, **Copiar**, vá para **Cartão microSD › Jogos** e **Colar**.
2. **Por SSH (Linux):** `scp -r Heroes3 root@<ip-do-tablet>:/mnt/cartao/Jogos/`
3. **Pendrive** pelo cabo OTG: copie no pendrive e, no Arquivos do tablet, copie para Cartão microSD › Jogos.

Resultado esperado: `/mnt/cartao/Jogos/Heroes3/Data/H3ab_bmp.lod` existe. (Também vale `Início › Jogos › Heroes3`,
ou uma pasta a mais no meio, ex.: `Jogos/Heroes3/HoMM 3 Complete/Data`.)

### 4. Jogar

Toque no **Heroes III**. Na 1ª vez o lançador grava a configuração do tablet (`~/.config/vcmi/settings.json`) e cria
`Jogos/Heroes3/.vcmi/` (jogos salvos, mods e cache ficam ali, no cartão).

## Controles no toque

O VCMI tem controle de toque próprio (o mesmo da versão Android), ligado pelo lançador:

- **tocar** = clique;
- **segurar** (~0,6 s) = botão direito (informação da criatura, do herói, do objeto);
- **arrastar** no mapa de aventura = rolar o mapa;
- no combate: tocar na casa de destino/no inimigo.

## Configuração aplicada pelo lançador

800×480 em tela cheia com **escala automática** (o jogo precisa de 800×600 lógicos, então a imagem é reduzida para
~80%), driver OpenGL ES 2 (GPU Mali-400), 30 quadros/s sem vsync, sem animação de terreno e de objetos, sem animação
do livro de magias, música em 30% e efeitos em 60%, sem vídeos (o pacote é compilado sem FFmpeg), interface em
português (ou inglês, conforme o idioma do sistema). Os textos do jogo (nomes, histórias) vêm na língua dos dados.

### Maior e mais leve (padrões do pacote, REV 4, 21/12/2026)
- **Por que a interface é pequena:** o VCMI precisa de no mínimo 800×600 lógicos (cidade, batalha e herói têm esse tamanho
  fixo). Na tela de 800×480 o máximo possível é 80%: o jogo desenha em 1000×600 e reduz. Maior que isso cortaria as telas fixas.
- **Padrões do tablet** (valem só para o que você não mudou no menu de opções do jogo):
  - zoom do mapa 125%, com a **pinça** para aproximar ou afastar;
  - fontes 1,2x (TTF);
  - 20 quadros/s;
  - log do jogo em "info" (menos escrita no cartão).
- **A REV 3 caía** no 1º turno da IA (SIGSEGV). A REV 4 voltou à compilação da REV 2 e tirou a escala fixa de 80%, a batalha
  rápida e a busca mais curta da IA (Nullkiller), até um teste A/B achar o culpado (suspeitos: `-mfpu=neon` e a escala).
- **Mapa recomendado:** **pequeno (S, 36×36) com 2–3 jogadores.** O tempo do turno da IA cresce com o tamanho do mapa e o número
  de IAs; num mapa pequeno com 2 IAs foram ~10 s por turno (20/12, antes dos ajustes).

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

- **Dentro do jogo (20/12, build 20261220-1618):** mapa "good to go" com 3 turnos de IA (Nullkiller) em 31 s, música tocando, sem core (5/5).

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu pronto | 4,5 s no 1º início, 2,3 s depois / ~7 s |
| RAM do jogo (VmRSS) | 56–57 MB no menu |
| CPU no menu | ~87% |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas; toque em NEW GAME responde |
| Mapa (20/12) | `--testmap "MAPS/good to go"`: mapa carregado e 3 turnos de IA em 25 s, IAs carregadas, música tocando, sem core (`vcmi-dentro.sh`) |
| IA | aventura: **Nullkiller** (o padrão do VCMI 1.7 é o Nullkiller2, mais pesado, que não vai no pacote: com ele o jogo abortava ao terminar de carregar o mapa, corrigido em 20/12); batalha: BattleAI. As IAs rodam no processo do cliente (no tablet) |
| Música | **com música** desde 20/12: a SDL2_mixer da Loja tem MP3 (decodificador dr_mp3 embutido, +32 KB) |
| Conhecido | sem os vídeos (`.vid`, não copiados para poupar espaço) a taverna fica sem animação; o VCMI ignora o SIGTERM (fechar pelo menu do jogo) |


| Item | O que se sabe | Situação |
|---|---|---|
| Tamanho do app | pacote da loja: 11,1 MB para baixar, 27,1 MB instalado (+ bib-boost 1 MB e as bibliotecas SDL2 já usadas por outros jogos); `vcmiclient` 8,3 MB + `libvcmi.so` 8,5 MB + IAs 2,4 MB | medido no build `20261219-2223` |
| Processador | 1 núcleo Cortex-A8 a 1 GHz; o VCMI usa TBB (threads), aqui sem paralelismo | turnos da IA devem ser lentos em mapas M/L — *a confirmar no tablet* |
| Memória | 462 MB no total, ~384 MB livres com o sistema; zram + swap no cartão | mapas S devem caber; L/XL arriscados — *a confirmar no tablet* |
| Tela | 800×480; o VCMI exige 800×600 lógicos → escala ~80%, texto menor e um pouco borrado | *a confirmar no tablet* |
| GPU | SDL2 com OpenGL ES 2 (lima) | *a confirmar no tablet* |
| Tempo de abertura | carregar os `.lod` do cartão | *a confirmar no tablet* |
| Jogabilidade | por turnos: combina com o toque e tolera lentidão | *a confirmar no tablet* |

Recomendação inicial: mapas **S** ou **M**, poucos jogadores do computador, dificuldade baixa/normal.

---

## Summary (English)

- Tablet defaults (REV 4): map zoom 125% (pinch to zoom), 1.2x fonts, 20 fps, "info" log level (REV 3 crashed on the first AI turn; its NEON build, fixed 80% scaling, faster battles and lighter AI search were rolled back). Recommended: small (S) maps with 2–3 players.

**Heroes III** on Brisa OS (Ainol Novo 7, Allwinner A13) runs on **VCMI 1.7.5** (GPL-2.0+, <https://vcmi.eu>), a free
engine. This folder holds only our free parts (Buildroot package, store recipe, launcher `jogo-heroes3`, the
"missing files" screen `heroes3-dados`, icon). **Game data is never included.**
You need **Heroes III Complete** (GOG recommended: https://www.gog.com/en/game/heroes_of_might_and_magic_3_complete_edition) or **Shadow of Death** (CD); the Steam **HD Edition does not work**
(it lacks the Armageddon's Blade `H3ab_*.lod` files), nor do RoE/AB alone, the Loki Linux port or (in practice) the
Mac CD. Copy the `Data`, `Maps` and `Mp3` folders (from a Windows install, from the GOG installer via
`innoextract -e setup_*.exe`, or from the CD) to `/mnt/cartao/Jogos/Heroes3` on the tablet (via the NAS and the Files
app, `scp`, or a USB stick). Install "Heroes III" from the Store; without data it shows a native screen explaining
where to copy. Touch: tap = click, hold = right click, drag = scroll the map. Performance on the 1 GHz single-core,
462 MB tablet is still to be confirmed; start with small maps.
