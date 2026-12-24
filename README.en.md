[🇧🇷 Português](README.md) · 🇺🇸 English

# Brisa Games (Brisa Jogos)

Classic PC games on a 2012 tablet (Allwinner A13, single core at 1 GHz, 512 MB of RAM) through **free engines**,
packaged for **[Brisa OS](https://github.com/Brisa-OS/brisa-os)** with touch controls.

| Folder | Game | Engine | Data |
|---|---|---|---|
| `corsixth/` | Theme Hospital | CorsixTH | from the original game |
| `devilutionx/` | Diablo + Hellfire | DevilutionX | from the original game |
| `vcmi/` | Heroes of Might and Magic III | VCMI | from the original game |
| `opendune/` | Dune II | OpenDUNE | from the original game |
| `starcraft/` | StarCraft | Stratagus + Stargus | from the original game |
| `seven-kingdoms/` | Seven Kingdoms | 7kaa | free, bundled |
| `freeciv/` | Freeciv | Freeciv | free, bundled |

Each folder has the Buildroot package (`buildroot/`), the store recipe and launcher (`loja/`), our touch patches and
a step-by-step guide (`LEIA-ME.md`, in Portuguese) saying exactly which files to copy from **your own copy** of the
game (CD, GOG or Steam), plus performance notes on the A13.

**The original game data is NOT in this repository, in the store or in the system image**, and never will be.

## Hardware

Brisa OS was built and tested on **one specific device**. Other hardware needs adapting (the DTS, U-Boot, drivers
and touch calibration are this tablet's), but the interface, the store and the apps do not depend on it: see
[which tablets are most likely to work](https://github.com/Brisa-OS/brisa-os/blob/main/docs/en/compatibility.md) and
[how to port it](https://github.com/Brisa-OS/brisa-os/blob/main/docs/en/porting.md).

| Item | Part |
|---|---|
| Tablet | **Ainol Novo 7 Rainbow** (7"), generic **SC3076N_V02** mainboard (revision V02, 2012; used by several brands) |
| SoC | **Allwinner A13** (sun5i): single **ARM Cortex-A8** core at 1 GHz, **Mali-400 MP1** GPU (Mesa/lima) |
| PMIC | X-Powers **AXP209** |
| RAM | **512 MB** DDR3 (2× SK Hynix H5TQ2G83EFR, 16-bit bus) |
| Storage | 4 GB **Hynix H27UBG8T2BTR** NAND (MLC, used in SLC mode = ~2 GB) + microSD |
| Display | 7" RGB LCD, **800×480**, LED backlight |
| Touch | capacitive, LT70020A1 sensor with a **Silead GSL1680** controller (I2C) |
| Wi-Fi | **Realtek RTL8188EUS** (USB, 802.11n; swapped in by the author, `rtl8xxxu` driver). Original: MediaTek MT7601U |
| Battery | 3.7 V, 2300 mAh |
| Buttons | Power, Volume −/+, Home (LRADC) |
| Ports | micro-USB OTG (also used in FEL mode for flashing), microSD, DC charger, headphones |

Details, board photos and the reverse-engineering diary (in Portuguese): [`docs/01-hardware.md`](https://github.com/Brisa-OS/brisa-os/blob/main/docs/01-hardware.md).

## Authors

Created together by **Alan Grossi** and **Claude** (Anthropic) in 2026: Alan defines the product, builds and tests
the hardware and approves every release; Claude, through Claude Code, writes the code, the build scripts and the
documentation. Commits carry both names.

## License

Our recipes, launchers, tests and guides: GPL-2.0 or later. Each engine keeps its own license, and the patches in each
folder follow the license of the engine they change (DevilutionX is source-available under the *Sustainable Use
License*, not free software). Origin and license of the engines and icons: [`CREDITOS.md`](CREDITOS.md).

Game names are trademarks of their owners; this project is not affiliated with them.
