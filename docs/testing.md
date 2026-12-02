# What was tested

Every run of Hamweard in the lab, by date. How a return works is in
[how-it-works.md](how-it-works.md); the reset oracle that checks a return against a fresh
start is in [CONTRIBUTING.md](../CONTRIBUTING.md#the-reset-oracle).

Every run was in the EU4 engine lab, on 1.37.5. Not tested: the Steam lobby clean-up with a
lobby open, and the windows and modes listed under [Limitations](limitations.md). The
multiplayer check was read from the game's code first, then tested with a second player on
6 November 2026.

## First runs on Steam

Single player on Steam with a vanilla profile (lab `docs/anvil-menu-patch.md`). In one process:
Back from the country selection, Exit to Menu, loading the same save again, Continue game with
the refreshed record, and seven returns in a row reach the menu without a restart, and
`anvil-game` ends and starts its sessions. Without the sprite-draw hook
([Windows a campaign leaves behind](how-it-works.md#windows-a-campaign-leaves-behind)):

- seven campaigns in a row (30 days each), seven Exit to Menu and two Back: no crash, no
  `Should not be lazy loaded`, no popup left in the GUI root after any return;
- five more campaigns in a fresh process, four of them with a war, a battle (the end-of-battle
  window) and a peace (the end-of-war window), three of them about two years long and one three
  years long without a war: the same result. The return to the menu took 3.5 to 4 seconds after
  each.

That is 12 campaigns without the hook, and earlier versions ran several more seven-campaign
series.

## GOG 1.37.5.2 (3 November 2026)

Lab `docs/hamweard-gog.md`, Anvil with `absent` symbols, vanilla profile, Steam-made saves: five
campaigns of 30 days in one process, five Exit to Menu and two Back, seven returns in 4.0 to 4.5
seconds each, no crash and no warning in `anvil.log`.

## Saves, ironman, mods and Bellows (4 November 2026)

Lab `docs/anvil-menu-patch.md`, with Hamweard 1.1.0 from the release, Anvil 1.9.0 with its
overlay and log throttle, and Tongs 0.26.0: 66 returns in eight game runs, no crash, no
`Should not be lazy loaded`, no popup left in the GUI root after any return, and each run ended
with the game's own Exit button or Exit Game, or with a clean restart.

- **Saves after a return:** new games (not only loaded saves), Save Game, Load Game in the menu
  and in a running campaign, autosaves, and the same save loaded in a fresh process and after
  three returns: the two saved files differ only in the campaign id and the random seed.
- **Changing country:** the console's `tag` and observer mode, each followed by Exit to Menu and
  loading the save again.
- **Naval battles:** four campaigns with a war at sea and at least six end-of-naval-battle
  windows.
- **Multiplayer menu:** the Game Browser and a scan of the Internet list after a return, then
  Back. No hosting.
- **Ironman with the opt-in of that version:** Steam and GOG, new campaigns after a return, two
  in a row, the save on leaving and loading it again.
- **Mods:** Anbennar with Proper 2K UI Enhanced (9 returns, returns in 5.5 to 6.6 seconds), and
  a copy of a ten-mod playset (8 returns, one campaign over a year long).
- **Bellows 0.19.0 and the Anvil overlay alongside:** 23 returns in a row, the menu at 163 frames
  per second at the end.
- **Bellows 1.3.0 with default settings and the overlay alongside (7 November 2026, Steam,
  Hamweard 1.2.0 and Anvil 1.13.0 from the release files):** after 5 returns without mods and 3
  with Anbennar, a new campaign matched one from a fresh process with Bellows, 1,681,409 and
  5,764,559 lines, only the campaign id differs. One run each, no crash.
- **GOG:** a save made on GOG, Continue game, ironman, a campaign of 400 days, 5 returns.

The state reset fixes of 1.1.2 were tested the same day. The same seed gave the same new
campaign byte by byte, the campaign id apart, in a fresh process and after returns from
campaigns started in 1444, 1453 and 1508, from a save of a 1508 start, from a 1519 save, and
after Back with a later date or a save picked in the list; on GOG after three returns as well.
A ten-mod playset gave the same result. The menu's checksum stayed the same.

The achievement list and the multiplayer check of 1.1.2 were tested too, with 27 returns in one
process, 13 Exit to Menu and 14 Back, no restart and no crash. After a return the list stayed
empty, and a normal save had no `achievement` block, also after an ironman save, a country
change and a save that still has the block. An ironman save loaded after each of those had its
52 achievements, and a new ironman campaign said achievements can be earned.

## Canals and ironman by default (5 November 2026)

- **Canals:** after a 1719 save with canals on Steam and on GOG, a new campaign matched a fresh
  one, with no restart, 0 naval distances different and the campaign id the only other
  difference. Anbennar, which applies a canal at every start, matched a fresh start the same
  day, and returned from ironman without a restart.
- **Ironman on by default,** with no `anvil.toml` entry for the plugin, on Steam and GOG: no
  warning, achievements can be earned, and a return without a restart. On GOG a month of play
  after a return ran the game's achievement check on all 175 achievements, as in a fresh
  process, and the game state in the save on leaving was the same, byte by byte, as with the
  game's own exit.

## Hard return test (6 November 2026)

On 1.1.3 and the fixes after it, with the same seed each time. Save lines are compared with a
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

A return took 3.3 to 3.8 seconds with **Back** and 5.5 to 6 with **Exit to Menu** without mods,
and 5.8 to 6.3 and 8 to 10.7 with Anbennar. Two bugs came up in that test and are fixed: a
Random New World map changed the next campaign's missions (such a return restarted the game
until [#118](https://github.com/happy-dwarf-team/hamweard/issues/118) put the map back), and a
custom nation designed in the lobby and left behind with **Back** joined the next campaign.

## Memory fixes (9 November 2026)

Lab `docs/hamweard-memory-fix.md`, with a heap tracer and in returns in a row with new and
loaded campaigns, the save of a new campaign after the returns compared with one from a fresh
start (`-seed=12345`):

| Game | Returns in one process | Crashes | New campaign after the returns |
| --- | --- | --- | --- |
| Steam, Anbennar | 22 (12 campaigns, 5 of them loaded; before the fix for loaded saves) and 11 (8, 5 loaded) | 0 | 5,764,559 lines, the same as a fresh start with Hamweard and one without it |
| GOG 1.37.5.2, no mods | 22 (12, 5 loaded; before the fix for loaded saves) and 11 (8, 5 loaded) | 0 | 1,648,632 lines, the same |

## The "no heir" character and fired delayed events (11 November 2026)

- **Characters of a country without one,** with `-seed=12345`: the game's "no heir" character
  kept the culture an Anbennar event gave it, and a new campaign after a return then took
  another path on its eighth day. With the fix, on Steam with Anbennar and 2 returns, the random
  log of 10 days of play equalled a fresh start's in two runs, all 738,015 lines, and the save
  after them differed only in the campaign id. On GOG 1.37.5.2 without mods, after 6 returns, a
  30-day campaign matched a fresh start run by the same test driver, the campaign id and its
  length apart. No crash in either.
- **Fired delayed events** (lab eu4-engine-lab#39): the plugin deleted the same number of
  events after each campaign of a kind: 6,033 after a new Anbennar campaign of 3 days and
  10,061 after a loaded one. Without mods it deleted none, as the tracer led to expect.

## Text box pan gestures (12 November 2026)

Lab eu4-engine-lab#39. A heap tracer on GOG 1.37.5.2 without mods, three **Back** and two
campaigns, compared with 1.3.3: a campaign left no pan gesture behind, where 1.3.3 left 3,111
(0.61 MB), and a **Back** left 0 to 3, where 1.3.3 left about 890. Nothing else the text boxes
made was lost instead, and every part of the memory a return left was the same size or smaller.
With Anbennar on Steam, the tracer found no pan gesture left after a campaign and two **Back**.
In the returns below, the plugin deleted about 890 pan gestures after each **Back** and 3,500 to
4,200 after each campaign.

Both the delayed events fix and this one passed the same two checks:

- Anbennar on Steam, `-seed=12345`, a new campaign after 2 returns, 10 days: the random log
  (`-randomlog`) was the same as without Hamweard, 738,015 lines, and the save of day 10 differed
  only in `campaign_id`.
- 11 returns in a row with 8 campaigns, 5 of them loaded, without a crash, in Anbennar on Steam
  and on GOG 1.37.5.2 without mods.

## Leaders and the AI's strength caches (21 November 2026)

With the reset oracle ([CONTRIBUTING.md](../CONTRIBUTING.md#the-reset-oracle)) and five of its
arms: vanilla 1444, the Russia 1719 save, a late 1821 save, Anbennar, and GOG 1.37.5.2. Each arm
compares a fresh process with one after three returns.

- **Leaders** ([#112](https://github.com/happy-dwarf-team/hamweard/pull/112)): the plugin freed
  about 3,400 leaders at the return from a new campaign without mods and 4,313 after the 1719
  save; with Anbennar it freed about 7,100. Most of them were mercenary captains. No leader was
  kept for another type. Every arm had equal saves and equal draw counts, and every random log
  day was the same apart from two capture days of the 1719 save. No run crashed.
- **Strength caches** ([#108](https://github.com/happy-dwarf-team/hamweard/pull/108)): the clear
  ran at all 15 returns of the same arms without a crash. Each time it found the caches already
  empty: `0 entries of the last campaign cleared`. A return with entries left (the AI army map
  mode after the last AI day) was not reproduced.
