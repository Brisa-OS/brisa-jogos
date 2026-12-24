# Seven Kingdoms no Brisa OS (7kaa)

App **Seven Kingdoms** da Loja do Brisa OS, para o tablet Ainol Novo 7 (Allwinner A13). Roda o **Seven Kingdoms:
Ancient Adversaries** (Enlight, 1997), estratégia em tempo real no estilo do Age of Empires: reinos de sete povos,
comércio, espionagem, diplomacia e batalhas. A Enlight liberou o jogo inteiro (código **e** dados) em 2009 e o projeto
**7kfans** mantém a versão atual. Esta pasta tem o que é nosso: pacote do Buildroot, patch de toque, receita da Loja,
lançador e ícone.

| | |
|---|---|
| Motor e dados | 7kaa **2.15.5**: <https://github.com/the3dfxdude/7kaa> (<https://7kfans.com>) |
| Licença | GPL-2.0 (código e dados) |
| Fonte usada | `7kaa-2.15.5.tar.xz` oficial, sha256 `350a2681985feb4b71d20677d1a6d11921b9e3d97facbc94e4f020e848d8ab2b` |
| Patch nosso | `0001`: toque → mouse (segurar = botão direito) |
| Idioma | português do Brasil (tradução do 7kfans, **parcial: ~590 de 1.634 textos**; o resto aparece em inglês) ou inglês, conforme o idioma do sistema |
| Ícone | desenho próprio (castelo), estilo dos ícones do Brisa |
| Modo | só um jogador (sem `enet`/`curl`: o multijogador do 7kaa exige FPU x87, que o ARM não tem) |

## O que você precisa ter

**Nada além do app.** Os dados do jogo são livres e vêm dentro do pacote da Loja (~100 MB instalados): campanha,
cenários, tutorial, enciclopédia, músicas e sons. Não use CDs antigos do Seven Kingdoms (1997/1998): os dados livres
já são os mesmos, atualizados.

## Arquivos necessários

Nenhum para copiar. O jogo fica em `/usr/share/7kaa` (instalado pela Loja). Configuração e jogos salvos ficam em
`/root/.config/7kaa/` (o lançador cria o `config.txt` com tela cheia e proporção mantida na primeira vez).

## Passo a passo

1. Abra a **Loja** no tablet → **Jogos** → **Seven Kingdoms** → **Instalar** (download de ~43 MB).
2. Toque no ícone **Seven Kingdoms** no menu. O jogo abre em tela cheia, em português (a tradução do 7kfans é parcial: parte dos textos fica em inglês).
3. Comece pelo **Tutorial** (menu *Single Player* → *Training*), que ensina os controles do jogo.

Se o jogo abrir em inglês e você quiser português: **Configurações** → **Idioma** → Português (e abra o jogo de novo).

## Controles no toque

O jogo original usa o botão esquerdo para **selecionar** e o direito para **dar ordens**. No tablet (patch `0001`):

| Gesto | Vira | Uso |
|---|---|---|
| **tocar e soltar** | clique esquerdo | selecionar unidade/construção, botões, menus |
| **tocar e arrastar** | arrasto com o esquerdo | caixa de seleção de várias unidades |
| **segurar parado ~0,5 s** | clique direito no ponto | **ordem**: mover, atacar, entrar, construir |
| **dois dedos arrastando** | rolagem | mover o mapa (já existia no 7kaa) |
| tocar no **minimapa** | — | levar a vista para lá |

O toque longo do sistema (copiar/colar) não atrapalha: com o dedo na tela, o jogo ignora o botão direito que o
sistema manda. O teclado virtual fecha sozinho ao abrir o jogo; em retrato, a tela vira para paisagem e volta depois.

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu pronto | 1,2 s / ~9 s |
| RAM do jogo (VmRSS) | 23 MB |
| CPU no menu | 45–47% (era 83%) |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas; toque em SINGLE PLAYER responde |
| Corrigido pelo teste | os menus giravam sem parar: patch `0002` (quadros a 30 q/s e pausa de 2 ms entre eles) |


| Item | Medido / esperado | Situação |
|---|---|---|
| Tela | o jogo é 800×600 fixo: no tablet aparece **640×480 centrado** (escala 0,8 pela GPU, barras nas laterais); textos pequenos | a confirmar no tablet |
| Memória | jogo de 1997 (pedia 16 MB); esperado **60–120 MB** com o SDL2 e o OpenAL | a confirmar no tablet |
| Processador | pedia um Pentium 90; o desenho é em software (800×600) e o SDL só escala: deve rodar, mais lento em batalhas grandes | a confirmar no tablet |
| Som | OpenAL (música e efeitos) | a confirmar no tablet |
| Toque | segurar = ordem; alvos pequenos por causa da escala 0,8 | a confirmar no tablet |
| Tradução | pt_BR por locales próprios do pacote (`LOCPATH=/usr/share/7kaa/locales`: C.UTF-8 + LC_MESSAGES do pt_BR; a imagem só tem C.UTF-8, com o qual o gettext ignora o `LANGUAGE`); testado no notebook | a confirmar no tablet |

---

## Summary (English)

**Seven Kingdoms** app for Brisa OS (Ainol Novo 7 tablet, Allwinner A13): *Seven Kingdoms: Ancient Adversaries*
(Enlight, 1997), an Age of Empires-style real-time strategy game whose code **and data** were released as free
software (GPL-2.0) in 2009 and are maintained by 7kfans (7kaa 2.15.5). Everything comes with the store package; there
is nothing to copy. Our patch adds touch support: tap = left click, drag = selection box, hold ~0.5 s = right click
(orders), two fingers scroll the map. The 800×600 game is shown at 640×480 centred on the 800×480 screen. Single
player only. Portuguese (Brazil, partial translation) or English according to the system language. Performance on the 1 GHz A13 is still
to be confirmed on the device.
