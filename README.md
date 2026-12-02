# Hamweard

[![build](https://github.com/happy-dwarf-team/hamweard/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/happy-dwarf-team/hamweard/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/happy-dwarf-team/hamweard)](https://github.com/happy-dwarf-team/hamweard/releases/latest)
[![Steam Workshop](https://img.shields.io/badge/Steam%20Workshop-Hamweard-1b2838?logo=steam)](https://steamcommunity.com/sharedfiles/filedetails/?id=3832650792)
[![License: MIT](https://img.shields.io/github/license/happy-dwarf-team/hamweard)](LICENSE)

**Back to the main menu without restarting the game.** With this
[Anvil](https://github.com/happy-dwarf-team/anvil) plugin, **Exit to Menu** in a campaign and
**Back** on the country selection screen of Europa Universalis IV take you to the main menu in a
few seconds, instead of closing and starting the game again.

**Install guide and details:
[anvil.happydwarf.dev/plugins/hamweard](https://anvil.happydwarf.dev/plugins/hamweard/).**

## What you get

- **Exit to Menu**, confirm, then **Quit** on the end-of-game screen: the main menu in a few
  seconds, in the same process.
- **Back** on the country selection screen does the same.
- **Continue game** points at your latest save, as after a restart.
- **Hold Shift** on that click to restart the game instead, as without the plugin. Anvil 1.23 or
  newer also has a **Restart game** button in the Anvil panel (`Ctrl+Shift+F12`).
- A new campaign after a return matches one from a fresh start in the lab's tests
  ([docs/testing.md](docs/testing.md)).

## Requirements

- EU4 1.37.5 on Steam, or the GOG build 1.37.5.2 or 1.37.5.0, Windows x64.
- [Anvil](https://anvil.happydwarf.dev/docs/install/) 1.10 or newer in the game folder. The GOG
  build 1.37.5.0 needs Anvil 1.15 or newer.

## Install

[Install the plugin](https://anvil.happydwarf.dev/docs/install-plugins/) from the **Catalog** tab
of Anvil Manager, the [Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3832650792)
or the [latest release](https://github.com/happy-dwarf-team/hamweard/releases/latest), and approve
it when Anvil asks. If you used the original EU4 Menu Patch, remove its DLL first.

## Limitations

Details and a troubleshooting table: [docs/limitations.md](docs/limitations.md).

- **Multiplayer:** Exit to Menu and Back restart the game in any multiplayer session. After a
  campaign, restart once before multiplayer (**Shift**+**Back**).
- **Memory** grows by about 20 MB per return without mods and 45 MB with Anbennar. Below 1 GB of
  the system's commit limit, a return restarts the game.
- **Ironman** works; an ironman save does not show in Continue game, so load it from the list.
- **A changed mod** needs a restart: a return does not read its files again.
- **Mods** were tested (Anbennar, a ten-mod playset), not all of them.

## Help

Questions: `#help-and-bugs` on the team's [Discord server](https://discord.happydwarf.dev/)
(Hamweard tag). A crash or anything odd after a return: an
[issue](https://github.com/happy-dwarf-team/hamweard/issues) with `anvil/anvil.log` and the
game's `logs/error.log` from that sitting.

## Building

```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DEU4_EXE="<EU4>/eu4.exe" -DEU4_DIR="<EU4>"
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
cmake --build build --config Release --target hamweard-check
```

[CONTRIBUTING.md](CONTRIBUTING.md) has the checks and the reset oracle,
[docs/how-it-works.md](docs/how-it-works.md) what the plugin changes in the game and the memory it
frees, and [docs/testing.md](docs/testing.md) every test.

## Thanks

Hamweard builds on the research and code of
[EU4 Menu Patch](https://github.com/YozoraTempest/EU4-Menu-Patch) by VulonLok (MIT): how to
return to the menu without a restart, the clean-up sequence and the game's offsets. Thank you!
From its 0.1.4 at `7752efd` come where the game restarts, what it leaves behind (the Steam
lobby, the minimap controller, pending diplomatic notifications, the Continue game record), the
fix for the crash when the same save is loaded again, the deferred world reset, the sites,
functions and structure offsets, and `src/menu_transition.hpp`. Hamweard's own part is the
Anvil plugin: the hooks through Anvil's `replace_block` and `swap_pointer`, the clean-up of the
windows a campaign leaves behind, the GOG builds and the tests. Thanks as well for publishing
the original under a licence that lets others build on it. Old English *hāmweard* means
"homeward": where the team's other tools are named after the forge, this one is the walk home
after work.

## License

MIT, see [LICENSE](LICENSE). Hamweard keeps the original's notice, (c) 2026 VulonLok
([EU4 Menu Patch](https://github.com/YozoraTempest/EU4-Menu-Patch)), next to the team's.
