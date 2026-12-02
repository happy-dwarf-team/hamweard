# Limitations and troubleshooting

What a player can run into with Hamweard, in full. The [README](../README.md) has the short list;
the [plugin's page](https://anvil.happydwarf.dev/plugins/hamweard/) has the install guide.

## Requirements

- EU4 1.37.5 on Steam, or the GOG build 1.37.5.2 or 1.37.5.0, Windows x64. On any other build
  Anvil does not load the plugin.
- [Anvil](https://anvil.happydwarf.dev/docs/install/) 1.10 or newer in the game folder. The GOG
  build 1.37.5.0 needs Anvil 1.15 or newer.

Tested in the lab in single player, in ironman and with mods, Anbennar among them, with up to 40
returns in one process. Multiplayer had one test with a second player
([What was tested](testing.md)).

## Going back and restarting

To go back to the main menu:

- In a campaign: **Exit to Menu** in the in-game menu, confirm, then **Quit** on the end-of-game
  screen.
- On the country selection screen: **Back**.

The main menu comes back in a few seconds, in the same process, and **Continue game** points at
your latest save, as after a restart. Without the plugin both buttons restart the game as usual.

To restart the game instead, as without the plugin, hold **Shift** on the click that leaves:
**Quit** on the end-of-game screen, or **Back**. The game closes and starts again with the same
launch options and mods; an ironman campaign is saved first, as at every Exit to Menu. Anvil
1.23 or newer also has a **Restart game** button in the Anvil panel (`Ctrl+Shift+F12`), on any
screen. Restart:

- before multiplayer after a campaign;
- after you change a mod's files (a return does not read them again);
- to get back the memory a return keeps.

## Limitations

- **Gameplay.** `affects_gameplay = false`: a return is meant not to change the simulation. The
  next campaign starts in the same process instead of a fresh one, so whatever the game keeps
  outside the campaign carries over unless Hamweard puts it back. It puts back the game's
  "no heir", "no ruler" and "no consort" characters, shared by every country without one (with
  Anbennar the "no heir" kept the culture a mod event gave it, and the next campaign drifted
  after a week), and the switches only the console or a tutorial turns on (`infinite_combat`, a
  fixed combat dice, `disable_dlc`, `run_year`, a tutorial's instant buildings and colonies),
  which the game never turns off again: each return restores what the first main menu had. It
  also clears the AI's army strength caches, which the game clears only at the end of each AI
  day and the AI army map mode (console `mapmode armyeval`) fills outside it. In the lab a new
  campaign after returns matched one from a fresh process ([What was tested](testing.md)),
  but that covers the campaigns and mods tested, not every mod or a long game.
- **Canals.** A canal changes the map itself, and the map outlives the campaign. The game's
  reset takes the canal's links out but leaves other movement costs and naval distances behind,
  so the plugin copies them before the first canal and puts them back on a return. If they
  cannot be put back, that return restarts the game, as it does without the plugin.
- **Random New World.** A Random New World map rewrites the map and the databases built on it
  once at startup: the colonial regions, the rivers and tree counts of the provinces. The
  game's own restore misses part of it (in the lab the next campaign gave Tortuga other
  missions than a fresh start did). So the plugin copies all of it before the first such map,
  together with what a canal changes, puts it back on a return and rebuilds the colonial
  regions. If it cannot be put back, that return restarts the game.
- **A save clicked in the Single Player list.** Click a save in the list, then a bookmark or a
  date, and the game resets the world without validating the history's effects and without
  naming the provinces after their owners. With or without the plugin, a campaign started from
  there had no province triggered modifiers and plain province names (Jämtland for Jemtland).
  Hamweard runs both, as a fresh start does (not in a multiplayer lobby). In the lab such a
  campaign got the 67 triggered modifiers of a fresh start and, in a sample of 16 of the 259
  renamed provinces, the names of a fresh start. Regiment names were not compared.
- **Multiplayer: no return, and one test with a second player.** In any multiplayer session,
  Exit to Menu and Back restart the game, as without the plugin. The plugin checks that itself:
  it stays loaded in a lobby and in a game with other players, and Anvil does not take its
  changes out. Tested on Steam with a host and a client, both with Hamweard: the game's usual
  out-of-sync check, which compares the random-number count and seed, reported nothing in about
  four months of game, a client who left and came back into the running campaign included. The
  test did not use `-hardoos`, which compares all 140 checksums of the game state.
- **Multiplayer after a campaign needs a restart.** The game marks a process that has played
  as possibly corrupted, and only a fresh process is meant to go on to multiplayer. After a
  return the Multiplayer button does nothing, and its tooltip says why. Restart the game once:
  **Shift**+**Back** on the country selection screen, or Anvil's **Restart game**.
- **The Steam lobby clean-up has not run with a lobby open.** It is ported from the original,
  and in a multiplayer session the game restarts instead. The GOG builds have no Steam lobby, so
  there is nothing to clean up there.
- **Ironman: on, with nothing to allow.** It works on Steam and GOG: the game saves when you
  leave, the save loads again, and a new ironman campaign after a return says achievements can
  be earned. One achievement was earned for real on Steam in a campaign after a return, so the
  proof is one case and the game's own state. An `allow_ironman` entry for Hamweard in
  `anvil.toml` does nothing. An ironman save does not update the game's Continue game record,
  so after a return Continue game points at your last normal save. Load the ironman save from
  the Single Player list.
- **Mods: tested, not all of them.** No game file changes, so the checksum stays the same.
  Anbennar with Proper 2K UI and a playset of ten interface and graphics mods ran without
  trouble. A mod that does something unusual when a campaign ends may still behave differently.
- **Not seen in a test:** some message popups (an heir to name, a new colonial nation).
- **Memory still grows with each return, more with a big mod.** The game's reset does not free
  all it read. In a row of returns the game grew by about 20 MB per return without mods and
  45 MB with Anbennar, and more after a late save ([Memory a return keeps](how-it-works.md#memory-a-return-keeps)).
  When less than 1 GB of the system's commit limit is left, a return restarts the game instead.

## Troubleshooting

Every return writes lines that start with `[hamweard]` to `<EU4>/anvil/anvil.log`. The log says
when the plugin chose a restart, and why. Each return's `world reset` line also gives the game's
private memory and the system's commit left after the reset, so a series of returns shows how
much each one kept.

| What you see | Why | What to do |
| --- | --- | --- |
| Exit to Menu or Back restarts the game | The plugin is not loaded | Open the Anvil panel (`Ctrl+Shift+F12`): is Hamweard loaded and approved? |
| The same, and the log says `the map could not be put back` | A canal or a Random New World map changed the map and the saved copy no longer fits it | Nothing to fix: a campaign does not start on the changed map, so the plugin restarts the game. |
| The same, and the log says `multiplayer` | A multiplayer session ends with a restart | Expected. |
| The same, and the log says `too little memory` | Less than 1 GB of the system's commit limit was left | Expected: the restart gives the memory back. |
| The same, and the log says `with Shift held` | Shift was down on the click that left | Expected: Shift asks for the game's own restart. Let go of Shift for a return. |
| Anvil refuses to load Hamweard | The game is another build, or the original EU4 Menu Patch changed the same code | Use EU4 1.37.5 on Steam or GOG 1.37.5.2 or 1.37.5.0, and remove the Menu Patch DLL. |
| The Multiplayer button does nothing after a return | The process has played, and only a fresh one goes on to multiplayer | Restart the game once: **Shift**+**Back** on the country selection screen, or **Restart game** in the Anvil panel (Anvil 1.23+). |
| Continue game does not show your ironman campaign | The game does not record ironman saves there | Load it from the Single Player list. |

A crash or anything odd after a return: open an
[issue](https://github.com/happy-dwarf-team/hamweard/issues) with `anvil.log`, and
`Documents/Paradox Interactive/Europa Universalis IV/logs/error.log`, from that sitting.
A question, or not sure it is a bug? Ask in `#help-and-bugs` on the team's
[Discord server](https://discord.happydwarf.dev/) with the Hamweard tag; what the team confirms
there is tracked in an issue.
