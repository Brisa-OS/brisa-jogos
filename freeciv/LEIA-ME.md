# Freeciv no Brisa OS

App **Freeciv** da Loja do Brisa OS, para o tablet Ainol Novo 7 (Allwinner A13). Estratégia **por turnos** no estilo
Civilization: fundar cidades, pesquisar tecnologias e construir um império, da Idade da Pedra à era espacial. O
Freeciv é **todo livre**, inclusive os dados (gráficos, regras, sons): **não precisa de nenhum jogo original**.
Tudo vem no pacote da Loja.

| | |
|---|---|
| Jogo | Freeciv 3.2.7: <https://www.freeciv.org> (código em <https://github.com/freeciv/freeciv>) |
| Licença | GPL-2.0 ou posterior (código e dados) |
| Fonte usada | `freeciv-3.2.7.tar.xz` de files.freeciv.org, sha256 `2720076d…7917` (ver `.hash`) |
| O que vai no tablet | só o **cliente SDL2** (interface própria, boa para toque, sem GTK/Qt) e o **servidor local** |
| Patch nosso | `0001`: **sem ICU** (a libicudata tem ~30 MB e o Freeciv só a usava para comparar texto sem diferenciar maiúsculas; ficou a comparação do C, só em ASCII) |
| Cortes para ficar leve | regras: só `classic` e `civ2civ3` (padrão); peças: só `amplio2` (isométrico, padrão) e `trident` (visto de cima); sem cenários, sem ferramentas (ruledit/manual/ruleup), sem instalador de modpacks, sem readline |
| Idioma | português do Brasil (tradução do próprio Freeciv) ou inglês, conforme o idioma do sistema |
| Ícone | o ícone oficial do Freeciv (GPL) |

## O que você precisa ter

Nada além do tablet: os dados são livres e já vêm no app.

## Passo a passo

1. **Loja** no tablet → **Jogos** → **Freeciv** → **Instalar**.
2. Abra o **Freeciv**. Na tela inicial, toque em **Começar novo jogo**: o cliente inicia sozinho o servidor local
   (`freeciv-server`) no próprio tablet, sem rede.
3. Escolha a nação e o líder e toque em **Começar**. Os jogos salvos ficam em `/root/.local/share/freeciv/saves`
   (autossalva a cada turno), as opções em `/root/.config/freeciv/`.

## Controles no toque

| Gesto | Ação |
|---|---|
| Tocar | clique (selecionar unidade/cidade, botões) |
| Tocar no **minimapa** | levar a visão até lá |
| Painel de ordens da unidade (canto) | mover, fortificar, fundar cidade, explorar… sem teclado |
| Tocar numa cidade | abre a cidade (produção, cidadãos) |

O teclado virtual fecha ao abrir o jogo. Em retrato, a tela vira para paisagem durante o jogo e volta depois.

## Desempenho e jogabilidade no Ainol Novo 7 (A13 1 GHz, 462 MB)

### Partida (teste automatizado `freeciv-dentro.sh`, 21/12/2026)

`scripts/testes/jogos/freeciv-dentro.sh` (no tablet): menu → Iniciar Novo Jogo → sala → Iniciar → mapa → segurar
fora do mapa → 3 turnos (conferidos pelos salvamentos automáticos) → fecha; core, OOM, GPU. **14/14 e 16/16.**

| Medida | Resultado |
|---|---|
| "Iniciar Novo Jogo" até a sala | 30–100 s com a tela parada (o servidor local sobe; não é travamento) |
| Sala → mapa | ~6 s |
| Fim de turno (IA) | 7–10 s |
| RAM do cliente | ~81 MB na partida |
| CPU parado no mapa | ~38% (não muda com a animação do cursor desligada) |
| Corrigido (REV 3) | **caía ao segurar o dedo** fora do mapa ou durante a espera do servidor (tile nulo; patch `0004-toque-segurar-fora-do-mapa`) |

### Medido no tablet (teste automatizado `jogos-teste`, 20/12/2026)

Duas aberturas (1º início e 2º), pelo mesmo comando do ícone; tempos a partir do toque. Menu parado, tela 800×480.

| Medida | Resultado |
|---|---|
| Janela / menu pronto | 3,6–4,7 s / ~11 s |
| RAM do cliente (VmRSS) | 35–36 MB no menu (o servidor sobe ao começar um jogo) |
| CPU no menu | 35–38% |
| Renderizador | GPU (Mali-400 pela lima/Mesa, conferido em `/proc/<pid>/maps`) |
| Teste | 18/18 nas duas aberturas; "Iniciar Novo Jogo" responde |
| Corrigido pelo teste | **não abria**: o freeciv recusa rodar como root (`ALWAYS_ROOT` no `freeciv.mk`); no 1º início abria numa janela com barra de título (a migração das opções do cliente sdl desfazia o `--fullscreen`; patch `0003`) |


| Ponto | O que se sabe | Situação |
|---|---|---|
| Processador | por turnos: o turno da IA pode demorar alguns segundos em mapas grandes; a interface não depende de tempo real | a confirmar no tablet |
| Memória | cliente + servidor no mesmo tablet; mapa pequeno e poucos jogadores de IA devem caber | a confirmar no tablet (medir com o Monitor) |
| Tela | cliente SDL2 em tela cheia, 800×480 | a confirmar no tablet |
| Recomendação inicial | mapa **pequeno**, 3–4 adversários | a confirmar no tablet |

---

## Summary (English)

**Freeciv** 3.2.7 for the Brisa OS store (Ainol Novo 7, Allwinner A13): free turn-based strategy in the style of
Civilization. Everything is free, including the data, and ships with the app; no original game is needed. Only the
SDL2 client (touch-friendly, no GTK/Qt) and the local server are built; our patch 0001 drops the ICU dependency
(~30 MB). Rulesets trimmed to classic and civ2civ3, tilesets to amplio2 and trident, no scenarios or tools. Tap =
click; use the minimap and the unit orders panel. Performance on the tablet: to be confirmed.
