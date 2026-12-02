# Test record

Every run of Hamweard in the lab, for anyone checking a claim. What a player gets and the
limitations are on the [plugin's page](https://anvil.happydwarf.dev/plugins/hamweard/). How a return
works is in [how-it-works.md](how-it-works.md). The reset oracle, which checks a return against a
fresh start, is in [CONTRIBUTING.md](../CONTRIBUTING.md#the-reset-oracle).

## How the tests were run

- In the EU4 engine lab, on one development machine, on EU4 1.37.5.
- "Matched" means: a new campaign with the same seed gave the same save as one from a fresh
  process, apart from the campaign id (and, where a row says so, its length or the random seed).
- "Returns" counts both **Exit to Menu** and **Back**.

Never tested: the Steam lobby clean-up with a lobby open, and some message popups (an heir to name,
a new colonial nation).

## All tests

| Date (2026) | Hamweard | Game and mods | What was checked | Result |
| --- | --- | --- | --- | --- |
| 1–2 Nov | first builds | Steam, no mods | [12 campaigns in two processes](#first-runs-on-steam) | no crash; each return 3.5 to 4 s |
| 3 Nov | first builds | GOG 1.37.5.2, no mods | [5 campaigns, 7 returns in one process](#gog-13752) | no crash, no warning; each return 4.0 to 4.5 s |
| 4 Nov | 1.1.0 (release) | Steam, GOG; Anbennar; a ten-mod playset; Bellows 0.19.0 | [66 returns in eight game runs](#saves-ironman-mods-and-bellows) | no crash |
| 4 Nov | 1.1.2 | Steam, GOG; a ten-mod playset | [the same seed after returns](#state-reset-and-achievements) | matched, byte by byte |
| 4 Nov | 1.1.2 | Steam | [the achievement list, 27 returns](#state-reset-and-achievements) | no restart, no crash; ironman saves keep their achievements |
| 5 Nov | not recorded | Steam, GOG; Anbennar | [canals; ironman with no `anvil.toml` entry](#canals-and-ironman-by-default) | matched; achievements can be earned |
| 6 Nov | 1.1.3 and fixes | Steam: no mods, Anbennar, Warhammer Fantasy Universalis; GOG | [hard return test, up to 40 returns](#hard-return-test) | matched; two bugs found and fixed |
| 6 Nov | not recorded | Steam, host and client | [multiplayer](#multiplayer) | no out-of-sync report in about four months of game |
| 7 Nov | 1.2.0 | Steam, no mods and Anbennar; Bellows 1.3.0 | [Bellows alongside](#saves-ironman-mods-and-bellows) | matched |
| 9 Nov | 1.3.1 | Steam, Anbennar; GOG 1.37.5.2 | [memory fixes, 33 returns each](#memory-fixes) | no crash; matched |
| 10 Nov | 1.3.2 | Steam: base game, Anbennar | [a year of play under a heap tracer](#long-campaign-fix) | no crash; same `error.log` lines as without Hamweard |
| 11 Nov | 1.3.3, 1.3.4 | Steam, Anbennar; GOG 1.37.5.2 | ["no heir" character, fired delayed events](#no-heir-character-and-fired-delayed-events) | random log equal for 10 days; matched |
| 12 Nov | the fix of 1.4.0 | GOG 1.37.5.2; Steam, Anbennar | [text box pan gestures](#text-box-pan-gestures) | none left after a campaign |
| not recorded | 1.6.0 | not recorded | [a save clicked in the Single Player list](#save-clicked-in-the-single-player-list) | the 67 triggered modifiers and the province names of a fresh start |
| 21–22 Nov | 1.7.0 | Steam: no mods, Anbennar, Random New World, canals; GOG 1.37.5.2 | [reset oracle, seven arms](#leaders-strength-caches-and-the-reset-oracle) | all passed |

## First runs on Steam

Single player, vanilla profile (lab `docs/anvil-menu-patch.md`), without the sprite-draw hook
([windows a campaign leaves behind](how-it-works.md#why-are-a-campaigns-windows-destroyed)).

| Run | Result |
| --- | --- |
| One process: Back from the country selection, Exit to Menu, loading the same save again, Continue game with the refreshed record, seven returns in a row | the menu without a restart each time; `anvil-game` ends and starts its sessions |
| Seven campaigns of 30 days in a row: seven Exit to Menu, two Back | no crash, no `Should not be lazy loaded`, no popup left in the GUI root |
| Five campaigns in a fresh process: four with a war, a battle and a peace (end-of-battle and end-of-war windows), three about two years long, one three years long without a war | the same; each return 3.5 to 4 s |

Earlier versions ran several more seven-campaign series.

## GOG 1.37.5.2

3 Nov, lab `docs/hamweard-gog.md`. Anvil with `absent` symbols, vanilla profile, saves made on
Steam.

| Run | Result |
| --- | --- |
| 5 campaigns of 30 days in one process: five Exit to Menu, two Back | 7 returns in 4.0 to 4.5 s each; no crash, no warning in `anvil.log` |

## Saves, ironman, mods and Bellows

4 Nov, lab `docs/anvil-menu-patch.md`. Hamweard 1.1.0 from the release, Anvil 1.9.0 with its
overlay and log throttle, Tongs 0.26.0. In all: 66 returns in eight game runs, no crash, no
`Should not be lazy loaded`, no popup left in the GUI root. Each run ended with the game's own Exit
button or Exit Game, or with a clean restart.

| What | Run | Result |
| --- | --- | --- |
| Saves after a return | new games, Save Game, Load Game in the menu and in a campaign, autosaves; the same save loaded in a fresh process and after three returns | the two saved files differ only in the campaign id and the random seed |
| Changing country | the console's `tag` and observer mode, each followed by Exit to Menu and loading the save again | works |
| Naval battles | four campaigns with a war at sea, at least six end-of-naval-battle windows | works |
| Multiplayer menu | the Game Browser and a scan of the Internet list after a return, then Back; no hosting | works |
| Ironman (the opt-in of that version) | Steam and GOG, two new campaigns in a row after a return, the save on leaving, loading it again | works |
| Anbennar with Proper 2K UI Enhanced | 9 returns | each return 5.5 to 6.6 s |
| A copy of a ten-mod playset | 8 returns, one campaign over a year long | works |
| Bellows 0.19.0 and the Anvil overlay | 23 returns in a row | the menu at 163 frames per second at the end |
| GOG | a save made on GOG, Continue game, ironman, a campaign of 400 days, 5 returns | works |

7 Nov, Steam, Hamweard 1.2.0 and Anvil 1.13.0 from the release files, Bellows 1.3.0 with default
settings and the overlay. One run each, no crash:

| Mods | Returns | New campaign after them, against a fresh process with Bellows |
| --- | --- | --- |
| none | 5 | 1,681,409 lines, only the campaign id differs |
| Anbennar | 3 | 5,764,559 lines, only the campaign id differs |

## State reset and achievements

4 Nov, Hamweard 1.1.2.

- **State reset:** the same seed gave the same new campaign byte by byte, the campaign id apart, in
  a fresh process and after returns from:
  - campaigns started in 1444, 1453 and 1508;
  - a save of a 1508 start and a 1519 save;
  - Back with a later date, or with a save picked in the list;
  - on GOG, three returns;
  - a ten-mod playset.

  The menu's checksum stayed the same.
- **Achievements and the multiplayer check:** 27 returns in one process (13 Exit to Menu, 14 Back),
  no restart, no crash. After a return the achievement list stayed empty, and a normal save had no
  `achievement` block, also after an ironman save, a country change and a save that still had the
  block. An ironman save loaded after each of those had its 52 achievements, and a new ironman
  campaign said achievements can be earned.

## Canals and ironman by default

5 Nov.

| What | Game | Result |
| --- | --- | --- |
| A new campaign after a 1719 save with canals | Steam, GOG | matched, no restart, 0 naval distances different |
| Anbennar, which applies a canal at every start | Steam | matched; the return from ironman needed no restart |
| Ironman with no `anvil.toml` entry for Hamweard | Steam, GOG | no warning, achievements can be earned, a return without a restart |
| A month of play after a return, ironman | GOG | the game's achievement check ran on all 175 achievements, as in a fresh process; the game state in the save on leaving was the same, byte by byte, as with the game's own exit |

## Hard return test

6 Nov, Hamweard 1.1.3 and the fixes after it, the same seed each time. Save lines compared with a
campaign from a fresh process.

| Run | Returns in one process | Save after them |
| --- | --- | --- |
| Steam, no mods | 40 (30 **Back**, 10 **Exit to Menu**) | 1,681,409 lines, only the campaign id differs |
| Steam, Anbennar | 7 | 5,764,559 lines, the same |
| Steam, Anbennar in ironman | 3 | the same |
| Steam, Warhammer Fantasy Universalis | 4 | 1,964,700 lines, the same |
| Steam, end of the game in 1821 from a 64.5 MB save | 1 | 1,681,452 lines, the same |
| Steam, the window of a lost game, then Quit | 1 | 1,681,409 lines, the same |
| GOG, no mods | 16, no crash, then 1 before a compared save | 1,648,632 lines, the same |

Time of a return:

| Mods | **Back** | **Exit to Menu** |
| --- | --- | --- |
| none | 3.3 to 3.8 s | 5.5 to 6 s |
| Anbennar | 5.8 to 6.3 s | 8 to 10.7 s |

Two bugs came up, both fixed:

- A Random New World map changed the next campaign's missions. Such a return restarted the game
  until [#118](https://github.com/happy-dwarf-team/hamweard/issues/118) put the map back.
- A custom nation designed in the lobby and left behind with **Back** joined the next campaign.

## Multiplayer

6 Nov, Steam, a host and a client, both with Hamweard. The multiplayer check had been read from the
game's code first.

- In any multiplayer session, Exit to Menu and Back restart the game; Hamweard stays loaded.
- The game's usual out-of-sync check, which compares the random-number count and seed, reported
  nothing in about four months of game, a client who left and came back into the running campaign
  included.
- The test did not use `-hardoos`, which compares all 140 checksums of the game state.

## Memory fixes

9 Nov, Hamweard 1.3.1, lab `docs/hamweard-memory-fix.md`. A heap tracer, returns in a row with new
and loaded campaigns, and the save of a new campaign after the returns compared with one from a
fresh start (`-seed=12345`).

| Game | Returns in one process | Crashes | New campaign after the returns |
| --- | --- | --- | --- |
| Steam, Anbennar | 22 (12 campaigns, 5 of them loaded; before the fix for loaded saves) and 11 (8, 5 loaded) | 0 | 5,764,559 lines, the same as a fresh start with Hamweard and one without it |
| GOG 1.37.5.2, no mods | 22 (12, 5 loaded; before the fix for loaded saves) and 11 (8, 5 loaded) | 0 | 1,648,632 lines, the same |

## Long-campaign fix

10 Nov, Hamweard 1.3.2, Steam. A heap trace of one year of the base game and of Anbennar, and saves
compared line by line with saves made without Hamweard at day 0 and after 10 and 30 days.

| Measure | Result |
| --- | --- |
| Memory lost in a year of the base game | 0.16 MB with the fix, 2.23 MB without |
| Of that, the subjects' modifiers | none with the fix, 1.97 MB without; 4.8 MB a year in Anbennar without the fix |
| Crashes | none |
| `error.log` | the same lines as without Hamweard |

Details and the two later save differences: the [1.3.2 changelog
entry](../CHANGELOG.md#132-2026-11-10).

## "No heir" character and fired delayed events

11 Nov, Hamweard 1.3.3 and 1.3.4.

- **The "no heir" character** (`-seed=12345`): it kept the culture an Anbennar event gave it, and a
  new campaign after a return took another path on its eighth day. With the fix:

  | Game | Returns | Play | Result |
  | --- | --- | --- | --- |
  | Steam, Anbennar | 2 | 10 days, two runs | the random log equal to a fresh start's, all 738,015 lines; the save differs only in the campaign id |
  | GOG 1.37.5.2, no mods | 6 | 30 days | matched a fresh start run by the same test driver, apart from the campaign id and its length |

  No crash in either. Steam without mods and GOG 1.37.5.0 were checked by their game addresses only.
- **Fired delayed events** (lab eu4-engine-lab#39): Hamweard deleted the same number of events after
  each campaign of a kind: 6,033 after a new 3-day Anbennar campaign and 10,061 after a loaded one.
  Without mods it deleted none, as the tracer led to expect.

## Text box pan gestures

12 Nov, lab eu4-engine-lab#39. A heap tracer on GOG 1.37.5.2 without mods, three **Back** and two
campaigns, compared with 1.3.3:

| After | Pan gestures left, 1.3.3 | With the fix |
| --- | --- | --- |
| a campaign | 3,111 (0.61 MB) | 0 |
| a **Back** | about 890 | 0 to 3 |

- Nothing else the text boxes made was lost instead, and every part of the memory a return left was
  the same size or smaller.
- With Anbennar on Steam, no pan gesture was left after a campaign and two **Back**.
- In the returns below, Hamweard deleted about 890 pan gestures after each **Back** and 3,500 to
  4,200 after each campaign.

The delayed events fix and this one both passed:

- Anbennar on Steam, `-seed=12345`, a new campaign after 2 returns, 10 days: the random log
  (`-randomlog`) was the same as without Hamweard, 738,015 lines, and the save of day 10 differed
  only in `campaign_id`.
- 11 returns in a row with 8 campaigns, 5 of them loaded, without a crash, with Anbennar on Steam
  and on GOG 1.37.5.2 without mods.

## Save clicked in the Single Player list

Hamweard 1.6.0 ([#88](https://github.com/happy-dwarf-team/hamweard/pull/88),
[#92](https://github.com/happy-dwarf-team/hamweard/pull/92)). Click a save in the list, then a
bookmark or a date, and the game resets the world without validating the history's effects and
without naming the provinces after their owners. With or without Hamweard, a campaign started there
had no province triggered modifiers and plain province names (Jämtland for Jemtland). Hamweard runs
both steps, as a fresh start does.

| Check | Result |
| --- | --- |
| Province triggered modifiers | the 67 of a fresh start |
| Province names, a sample of 16 of the 259 renamed provinces | the names of a fresh start |
| Regiment names | not compared |

## Leaders, strength caches and the reset oracle

21–22 Nov, Hamweard 1.7.0, the reset oracle
([CONTRIBUTING.md](../CONTRIBUTING.md#the-reset-oracle)). Each arm compares a fresh process with one
after three returns: the same seed, 60 days, the random log day by day and the save line by line.

| Arm | Result |
| --- | --- |
| vanilla 1444, Russia 1719, late 1821, Anbennar, GOG 1.37.5.2 | equal saves and equal draw counts; every random log day the same apart from two capture days of the 1719 save; no crash |
| Random New World, canals (Steam) | passed |
| all seven again, with the center-of-trade and save-load fixes | passed; a campaign with two saves loaded from the in-game menu ended as it does without the fixes |

- **Leaders** ([#112](https://github.com/happy-dwarf-team/hamweard/pull/112)): Hamweard freed about
  3,400 leaders at the return from a new campaign without mods, 4,313 after the 1719 save and about
  7,100 with Anbennar. Most were mercenary captains. No leader was kept for another type.
- **Strength caches** ([#108](https://github.com/happy-dwarf-team/hamweard/pull/108)): the clear ran
  at all 15 returns of the first five arms without a crash. Each time the caches were already empty
  (`0 entries of the last campaign cleared`). A return with entries left (the AI army map mode after
  the last AI day) was not reproduced.
