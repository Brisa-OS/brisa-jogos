🇧🇷 Português · [🇺🇸 English](README.en.md)

# Brisa Jogos

Jogos clássicos de PC num tablet de 2012 (Allwinner A13, 1 núcleo a 1 GHz, 512 MB de RAM) com **motores livres**,
empacotados para o **[Brisa OS](https://github.com/Brisa-OS/brisa-os)** com controles de toque.

| Pasta | Jogo | Motor | Dados |
|---|---|---|---|
| `corsixth/` | Theme Hospital | CorsixTH | do jogo original |
| `devilutionx/` | Diablo + Hellfire | DevilutionX | do jogo original |
| `vcmi/` | Heroes of Might and Magic III | VCMI | do jogo original |
| `opendune/` | Dune II | OpenDUNE | do jogo original |
| `starcraft/` | StarCraft | Stratagus + Stargus | do jogo original |
| `seven-kingdoms/` | Seven Kingdoms | 7kaa | livres, já vêm no app |
| `freeciv/` | Freeciv | Freeciv | livres, já vêm no app |

Cada pasta tem o pacote do Buildroot (`buildroot/`), a receita e o lançador da loja (`loja/`), os patches de toque e um
passo a passo (`LEIA-ME.md`) de quais arquivos copiar da **sua cópia** do jogo (CD, GOG ou Steam), com as impressões
de desempenho no A13.

**Os dados originais dos jogos NÃO estão neste repositório, na loja nem na imagem do sistema**, e nunca estarão.

## Hardware

O Brisa OS foi feito e testado em **um aparelho específico**. Em outro hardware precisa de adaptação (DTS, U-Boot,
drivers e calibração do touch são deste tablet), mas a interface, a loja e os apps independem dele: veja
[quais tablets têm mais chance](https://github.com/Brisa-OS/brisa-os/blob/main/docs/15-compatibilidade.md) e
[como portar](https://github.com/Brisa-OS/brisa-os/blob/main/docs/16-portar-para-outra-placa.md).

| Item | Peça |
|---|---|
| Tablet | **Ainol Novo 7 Rainbow** (7"), placa-mãe genérica **SC3076N_V02** (revisão V02, 2012; usada por várias marcas) |
| SoC | **Allwinner A13** (sun5i): 1 núcleo **ARM Cortex-A8** a 1 GHz, GPU **Mali-400 MP1** (Mesa/lima) |
| PMIC | X-Powers **AXP209** |
| RAM | **512 MB** DDR3 (2× SK Hynix H5TQ2G83EFR, barramento de 16 bits) |
| Armazenamento | NAND **Hynix H27UBG8T2BTR** de 4 GB (MLC, usada em modo SLC = ~2 GB) + microSD |
| Tela | LCD RGB de 7", **800×480**, backlight de LEDs |
| Touch | capacitivo, sensor LT70020A1 com controlador **Silead GSL1680** (I2C) |
| Wi-Fi | **Realtek RTL8188EUS** (USB, 802.11n; trocado pelo autor, driver `rtl8xxxu`). Original: MediaTek MT7601U |
| Bateria | 3,7 V, 2300 mAh |
| Botões | Liga, Volume −/+, Home (LRADC) |
| Conectores | micro-USB OTG (também usado no modo FEL para gravação), microSD, carregador DC, fone |

Detalhes, fotos da placa e o diário da engenharia reversa: [`docs/01-hardware.md`](https://github.com/Brisa-OS/brisa-os/blob/main/docs/01-hardware.md).

## Autores

Criado em parceria por **Alan Grossi** e **Claude** (Anthropic), em 2026: o Alan define o produto, monta e testa o
hardware e aprova cada versão; o Claude, pelo Claude Code, escreve o código, os scripts de build e a documentação.
Os commits levam os dois nomes.

## Licença

Receitas, lançadores, testes e guias nossos: GPL-2.0 ou posterior. Cada motor mantém a sua licença, e os patches de
cada pasta seguem a licença do motor que modificam (o DevilutionX tem código disponível sob a *Sustainable Use License*,
não é software livre). Origem e licença dos motores e dos ícones: [`CREDITOS.md`](CREDITOS.md).

Os nomes dos jogos são marcas dos seus donos; este projeto não tem ligação com eles.
