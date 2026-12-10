# How Hamweard works

For contributors: what Hamweard changes in the game, the memory it frees and the windows it
destroys. What a player gets is on the [plugin's page](https://anvil.happydwarf.dev/plugins/hamweard/);
the runs that back this page are in [testing.md](testing.md).

## Which game code does Hamweard change?

| Site | The game | The plugin |
| --- | --- | --- |
| `0x815CAE`, the Exit to Menu branch of the in-game idler's tick | sets the exit and restart flags: the game quits and starts again | in single player releases the campaign's leftovers, queues a new main menu and resumes at the stock epilogue; in a multiplayer session, the game's restart |
| `0x111DFD7`, Back on the country selection screen | the same flags | in single player queues the switch for the menu's next tick; in a multiplayer lobby, the game's restart |
| slot `+0x20` of the frontend idler vtable | the frontend tick | runs the queued switch, destroys the last campaign's windows, resets the world once the old idler is gone, forgets the achievement list the last loaded save carried, the achievements the last campaign unlocked and whether it saved to the cloud, and puts a map changed by a canal or Random New World back, or restarts the game if it cannot, then the stock tick |
| slot `+0x30` of the frontend idler vtable | builds the menu, starting with the loading screen | clears the last campaign's map objects first, so unit banners do not stand on the loading screen |
| `0x11BBD10`, the loading screen's update | fades the loading screen out over the main menu's intro | at the first frame of a main menu a return made, answers that the loading screen is done, and that menu starts with its intro time past the fade-in and the slide-off of its panels, so a return does not play the start-up intro again; start-up keeps it (an idea of [EU4 Harmony](https://github.com/KisinTheFlame/eu4-harmony), MIT) |
| `0x16C3028`, the texture loader's resize of a texture's transparency mask | resizes a bit vector that never gives back its words | frees a buffer larger than the new texture needs first (see [Which leaks does a return fix?](#which-leaks-does-a-return-fix)) |
| `0x468430`, the clear of the custom nations | forgets the nations of the lobby, only when a campaign starts | calls it on every return too, or a nation designed and left behind by **Back** would join the next campaign |
| `0x890D00`, Random New World | builds a Random New World map | the same, and before the first such map or canal the plugin copies the map's links, naval distances, the provinces' flags, passable neighbours and tree counts, and the colonial region definitions, to put them back after the world reset |
| `0x78F250`, the canals' application | rewrites the map's neighbours for a canal | the same, and before the first canal or Random New World map the plugin copies the map as above |
| `0x88AFD0`, the map's rebuild of its colonial regions | gives each province the colonial region of its definition; the reset runs it | calls it again after it put back the map of a Random New World campaign, whose definitions the reset used |
| `0x7E8470`, the history's walk | walks the history between two dates | does nothing while a return waits for its world reset: the new menu would walk it on the old world, which crashed after a start from a later date. In the reset's own walk it first validates the reloaded history, as the game does at startup: without that, triggers in history files stay unbound, and Anbennar's next campaign differed |
| `0x10F0510`, the main menu's Multiplayer button | opens the multiplayer screen, whatever the game's check says | does nothing after a return in a process that has played |
| `0x10EB5C0`, the main menu's multiplayer availability | gives the restart reason only with a Paradox session | gives it after a return without one too, so the button's tooltip always says why |
| `0x14E9030` (GUI manager create), `0x10A0735` (popup window), `0x803270`, `0x81AF10` | create windows, build the campaign GUI | the same, and the plugin notes which windows belong to the campaign |
| `0x5ED370`, the `if` effect's deleting destructor | frees an `if` effect but not the `else_if`/`else` branches chained to it | while the world resets, a new campaign starts or a save loads, deletes those branches too; elsewhere the stock destructor alone (see [Which leaks does a return fix?](#which-leaks-does-a-return-fix)) |
| `0x7E9490`, the history's move into a new campaign; `0x7E9820`, the history's destruction; `0x5CF740`, the load of a save | a new campaign deletes the history's effects; a save's load and the reset destroy the history | the same, with the branches freed for their duration; the game's exit stays the stock one |
| `0x233D8D0`, the country database | each country keeps a table of its idea groups, which the country's destructor never frees | frees the tables with the game's own `delete[]` just before the world reset |
| `0x93AE10`, `CCountryModifiers`' destructor | rebuilds a country's modifiers in place and frees the list of its subjects' modifiers, but not the modifiers in it | deletes those modifiers first, in the whole game (see [Which leaks grow during play?](#which-leaks-grow-during-play)) |
| `0x3296B0`, the assignment of `CCountryModifiers` | copies the list of its subjects' modifiers from the source over its own, without deleting the modifiers in its own; the clear of a country's cached data assigns an empty set this way | after the assignment, deletes each old modifier that neither set holds any more, in the whole game |
| `0x2E1A30`, the clear of a country | empties the country for its next use; frees the list of its main history but not the dated blocks in it | after the clear, deletes those blocks, except any the clear deleted through its second history list, in the whole game (see [Which leaks does a return fix?](#which-leaks-does-a-return-fix)) |
| `0x8A7AD0`, a Random New World's setup of its land provinces | empties each such province's history from the files by freeing only its list | after the setup, deletes each dated block a province's history no longer holds |
| `0x2EF4B8`, a country's serial daily update, after its delayed events | fires the delayed events whose days ran out and takes them out of the country's list without deleting them | notes those events, and deletes them after the reset of a return and after a save's load (see [Which leaks grow during play?](#which-leaks-grow-during-play)) |
| `0x4748FC`, the center-of-trade modifier update after its `new`; slot 0 of the static modifier's vtable | gives a country a new modifier per center of trade and loses the old ones; deletes a modifier | notes each new one and forgets one the game deletes; after the reset of a return and after a save's load, deletes those of the old world (see [Which leaks grow during play?](#which-leaks-grow-during-play)) |
| `0x152AAF0`, the text box's destructor | destroys a text box but not the pan gesture it made, unless the box has a scrollbar | first deletes that gesture, in the whole game, when the box's scrollbar never took it over (see [Which leaks grow during play?](#which-leaks-grow-during-play)) |
| `0x14DC240`, the unload of a load group of graphics; `0x156D730`, a sprite type's unload | the main menu's constructor unloads the in-game sprites, also a lazy type a window still shows | inside a group's unload only, keeps such a type loaded until its last sprite hides (see [Why are a campaign's windows destroyed?](#why-are-a-campaigns-windows-destroyed)) |

The world's potential corruption flag stays as the game keeps it through its reset. Only the
`-nudge` reason (2), which the reset flattens to 1, is put back. The original clears the flag after
every return; Hamweard does not.

## Why does a return take a few seconds?

About 3 of the 3.5 to 4 seconds of a return (lab, Steam, no mods) are the game's own world reset
(`reset_game` in `symbols.toml`). Almost all of that re-reads the databases and the history from
disk. That is what gives the next campaign a clean start, so Hamweard does not skip it. Loading a
save from the menu is the game's own path, and Hamweard adds nothing to it.

## How much memory does a return keep?

What stays is mostly the last campaign's world and GUI, and a small part of the history of each
campaign's countries. The leaks Hamweard frees are [below](#which-leaks-does-a-return-fix): with
Anbennar the largest was about 60 MB per **Back** and per campaign. In the lab:

| Case | Kept |
| --- | --- |
| The last campaign's world and GUI, after a campaign | about 35 to 55 MB without mods, 70 to 100 MB with Anbennar |
| A **Back** | about 8 MB without mods, 5 MB with Anbennar |
| A row of returns | about 20 MB per return without mods, 45 MB with Anbennar |
| A 1719 save, no mods, 20 returns in a row | about 4 MB more live heap data per return; over the first ten returns about 0.5 GB of freed heap space stays committed; after that about 8 MB per return |
| A Random New World campaign (1.7.1) | about 16 MB per return |

Below 1 GB of the system's commit limit, a return restarts the game instead. The time of a return
stayed the same over 40 returns in a row. The windows a campaign and the main menu leave in the GUI
root are destroyed at the next return ([below](#why-are-a-campaigns-windows-destroyed)).

At the new main menu's first frame the plugin asks the heaps to give back their free pages (`HeapSetInformation` with `HeapOptimizeResources`) and logs how much the process's commit fell (`the heaps gave back … MB of free pages`).

## Which leaks does a return fix?

The game's reset destroys the history and the countries it read, reads them again, and loses part
of what it destroys. 1.37.5 restarts the process instead, so there it never adds up. Hamweard frees
each of these at a return (heap tracer in the lab):

- **`else_if`/`else` branches.** The `if` effect's destructor frees the `if` but not the chain
  of branches that follows it in a script (the pointer at `+0xF0`), and nothing else points to
  them. So each time the history was destroyed, every such branch was lost with all it holds.
  Anbennar's country history calls scripted effects full of `else_if`: about 60 MB at every
  **Back**, every new campaign and every save loaded; a few kilobytes without mods. The plugin
  deletes the branches only while the world resets, a new campaign moves the history in, or a
  save's load destroys the old history; the rest of the game, its exit among it, keeps the
  stock destructor.
- **Transparency masks.** Each texture ID keeps a bit mask of its texture's transparent pixels,
  and a resize of such a mask never gives back its words. IDs pass from texture to texture as
  textures load again at a return, so a mask kept the buffer of the largest texture its ID ever
  had. The plugin frees a buffer larger than the new texture needs before the loader resizes it;
  a return logs the kilobytes freed since the last one. Found by
  [EU4 Harmony](https://github.com/KisinTheFlame/eu4-harmony) (MIT), about 0.74 MB a return there.
- **Idea group tables.** Each country gets a `bool[]` of its idea groups when the country files
  are read, and the country's destructor never frees it: 2.6 MB per return with Anbennar, 0.8 MB
  without mods. The plugin frees them with the game's own `delete[]` just before the reset.
- **Battles of a war's history.** Each battle in a war's history (`battle = { … }` in a save or
  in `history/wars`) has a result object that only its history entry and the war's list of
  battles point to. The war's destructor frees only the list and the entry's destructor only the
  entry, so every battle of every war was lost at each reset and each save loaded: 1.6 MB in
  about 5300 battles per return after a save from 1719, without mods. The plugin frees each
  battle with its entry, only while the world resets or a save loads; the rest of the game keeps
  the stock destructor. At a save loaded from inside a campaign the lab saw none freed: the load
  does not take the old wars apart inside that window.
- **History a campaign did not use up.** A new campaign moves each country's and province's
  dated history blocks from the files into the game. The clear of a country, which runs for
  every country at a reset and at a save's load, frees only its main history list, so the blocks
  still in it lost their last pointer. A Random New World map does the same earlier to the
  files' history of the land provinces it rewrites. About 9,400 entries and 1 MB per return to a
  new campaign from 1444, and 1.4 MB to a Random New World campaign (heap tracer, 25 November
  2026). The plugin deletes those blocks right after the game drops them, in the whole game.
- **Rulers, heirs and consorts of a save's history** (`monarch = { … }`, `heir = { … }`,
  `queen = { … }`). Only the characters read from `history/` or made in play go into the list
  the reset deletes, and the countries and history entries delete none of theirs, so every
  return lost the save's characters: about 9000 and 3 MB per return after a save from 1719
  without mods, about 1500 with Anbennar at 1444. While the world resets, the plugin notes the
  characters of each ruler, heir and consort entry as the entry goes, and deletes them after the
  countries are gone and before the game replaces its tables of object IDs. It deletes only
  plain characters (no placeholder for a country without one) that the reset's own list does not
  hold and no one else deleted.
- **Leaders.** No one deletes a leader when the world goes: a country frees only its list of
  leaders, a unit lets go of its leader, a mercenary company keeps its own, and a save's
  character holds its leader only by ID. The game then takes every leader out of its table of
  object IDs without deleting it: about 3,400 lost per return after a save from 1719 or a new
  campaign without mods, most of them mercenary captains, and 900 more that the 1719 save's
  characters carry. Right before the game deletes its history, the plugin deletes every leader
  still in that table. The countries, units and companies are gone by then, so it first clears
  the leader's links to its country and unit, and the leader's destructor then only frees the
  leader.
- **The AI's army agents.** Each AI country's king keeps the agents that command its armies in
  two lists: the active ones, and those cancelled and waiting to be deleted. The king's
  destructor frees both lists but not the agents in them: about 340–420 agents and 1 MB lost per
  return after a save from 1719 without mods. While the world resets, the plugin lets each king
  die as the game does, then deletes its army agents through their own destructor while the
  countries still live (by then the game has deleted the units and taken each one off its
  agent). It deletes only army agents whose owner is that king and that are not one of its child
  agents, which the king deletes itself.
- **Rebel factions.** No part of the game deletes the rebel factions the old campaign leaves: about
  1,300 after the 1719 save and 800 after a new campaign without mods, about 0.5 MB per return after
  that save (22 November 2026). Hamweard frees them at a return.
- **Estates' temporary modifiers.** An estate keeps each running change of its influence or
  loyalty (from an event or an interaction, for some years) as an object of its own, and deletes
  it when it runs out, but the estate's destructor frees only the list that holds them, so every
  return lost the ones still running. Just before the reset destroys the countries, the plugin
  deletes them the way an estate deletes one that ran out, and empties the lists.
- **Since 1.7.1:** the relations of the diplomatic history and the trade node definitions (about
  0.2 MB per return; [#124](https://github.com/happy-dwarf-team/hamweard/issues/124),
  [#126](https://github.com/happy-dwarf-team/hamweard/issues/126)), and the Random New World
  generator's working images, the map's previous rivers and the tile images (about 77 MB per
  generated map; [#127](https://github.com/happy-dwarf-team/hamweard/issues/127)–[#129](https://github.com/happy-dwarf-team/hamweard/issues/129)).

### A save loaded inside a campaign

A save loaded inside a campaign, from the in-game menu, goes through the same reset: the game
runs its world reset itself before it reads the save (`reset_gamestate`), and lost the same
things there, about 4 to 5 MB per load of a save from 1719 without mods (heap tracer,
22 November 2026). Around that reset the plugin frees what it frees around its own: the idea
group tables, the estates' modifiers, the historical characters, the leaders, the rebel
factions, the AI's army agents and the center-of-trade modifiers below. At the second load of
the 1719 save in a campaign it freed 1,380 idea group tables, 1,096 estate modifiers, 9,044
characters, 4,313 leaders and 1,312 rebel factions. The battle results a save's wars read are
still lost at each load.

### A bookmark after a save on the country selection screen

Pick a save in the single player list and then a bookmark or a date, and the country selection
screen runs the same world reset before the campaign starts, with the save's world in memory.
The plugin frees the same things around it. Not in a multiplayer lobby.

## Which leaks grow during play?

Four leaks grow while you play, with or without a return. Hamweard frees them in the whole game:

- **Subjects' modifiers.** Each time the game recalculates the modifiers of a country with
  subjects (every day for some countries, and after many actions), it gives the overlord one new
  modifier per subject and keeps it in a list (the country's modifiers `+0x6440`). The next
  recalculation throws the list away but not the modifiers in it: about 2 MB per year of play
  without mods (heap tracer, 10 November 2026), so a full campaign from 1444 kept several
  hundred MB it never used again. The plugin deletes those modifiers when the game rebuilds or
  destroys the list. Nothing else in the game points to them but the modifier they were added
  to, which goes with the same list. The game also drops the list when it clears a country's
  cached data (for every country at a reset and at a save's load, and once more at a campaign's
  start): it assigns an empty set of modifiers over the country's, and the old modifiers lose
  their last pointer (about 40 per campaign on a save from 1719, heap tracer, 25 November 2026).
  The plugin deletes those after the assignment. The tracer found nothing of this leak left
  after a **Back**, a new campaign or a loaded one.
- **Fired delayed events** (`country_event` with `days`). When one fires, the game takes it out
  of the country's list and never deletes it; only the country's destructor deletes the ones
  still waiting. The event's scope is copied for the event it fires, so nothing points to a
  fired one. Without mods few fire this way, but Anbennar's start-up events wait a few days:
  about 2.4 MB per campaign in the lab (heap tracer, Hamweard 1.3.1 tracer copy), and more as a
  campaign goes on. The game keeps running as before: the plugin only notes the events it fired
  and took out of the list, and deletes them, as the country's destructor does, once their world
  is gone, after the reset of a return and after a save's load. Its log counts them at each
  reset.
- **Text box pan gestures.** Every text box makes a pan gesture (a gesture recognizer for
  dragging its text), and only the list of gestures a widget owns gets deleted with it. A box
  without a scrollbar, or a hidden one, takes its gesture off that list, and the box's
  destructor leaves it: about 0.6 to 0.8 MB per campaign and 0.15 MB per **Back** without mods
  (heap tracer, lab eu4-engine-lab#39, 12 November 2026). Off the list the gesture gets no input
  and nothing but the box points to it. The plugin deletes it with the box, the way a widget
  deletes the gestures it owns, and only in the state the box left it in: off the list, tracking
  no finger, with the box as its only observer. Anything else is left as the game leaves it.
- **Center-of-trade modifiers.** Whenever the game recalculates a country's centers of trade
  (each load of a save, and each time a province changes owner or controller), it gives the
  country one new modifier per such province (`center_of_trade_modifier_new`) and throws away
  the list entries of the ones before, but not the modifiers: about 0.1 MB per return after a
  save from 1719 without mods, as much per load of a save inside a campaign, and more in a
  campaign where such provinces change hands (heap tracer, 22 November 2026). The game keeps
  running as before: the plugin only notes each one the game makes, and once a reset or a save's
  load has replaced the world, deletes those of the worlds before through their own destructor.
  If one of them is still on a country's list, that world is still there, and it keeps them all.

## Why are a campaign's windows destroyed?

1.37.5 never destroys the windows of a campaign: it restarts the process instead. Left alone,
every campaign left about 90 top-level windows behind, message popups among them, and their
icons stayed counted as shown. A lazy (`loadType = "INGAME"`) sprite loads its texture only when
that count was 0, so after the texture had been released the next campaign drew a freed handle:
the game logged `Should not be lazy loaded` for `MessageSettingsButton` (the settings button of
message popups) and crashed in `d3d9.dll` in the second to fourth campaign.

So the plugin records the windows the GUI manager creates (`0x14E9030`) from the in-game idler's
constructor on, and the window each message popup (`eu3dialog`, `0x10A06C0`) builds for itself
(`0x10A0735`). Once the outgoing idler is gone it destroys the ones still alive (checked in the
widget registry, by name), each hidden first, as the HUD reload does. It keeps windows named like
one of the fresh main menu's, `load_screen` and `console_wnd`. That removes about 100 to 160
windows per campaign, all popups included, and the shown count no longer grows.

That filter kept seven more per return, with names of the main menu's windows: the goto box and
the right-click menu of the in-game idler, and the goto box, right-click menu, tutorial's
minimized button and start game dialog (with its ironman save selection) of the main menu the
campaign replaced (`goto_box` and `rightClickMenu` twice each, `tutorial_minimized`,
`start_game_dialog`, `IronmanSaveSelectDialog`). Their owners die without destroying them: the
destructors of the goto box, the tutorial, the main menu and the in-game idler never read the
window's field, and the game setup's destructor never frees its start game dialog, which stays
in the GUI reload list with its ironman save selection. Nothing else holds them. The plugin
notes them when their owner is destroyed (slot 0 of the four vtables, and at a return for the
in-game idler) and, at the next return, destroys the windows still alive under that name and
frees each dialog with its own destructor, which destroys its window and leaves the reload list.

The windows a return destroys are the ones Hamweard knows of. A window of the campaign it does not
know of would still count its icons, and the main menu's constructor, which a return runs again,
unloads the whole in-game group of graphics (`0x14DC240`) whatever counts them. So inside that
unload, and only there, a lazy sprite type that sprites still show is not unloaded (`0x156D730`):
it stays loaded, and the last sprite that hides releases its texture as usual. `anvil.log` names
each type kept so, with its count (`sprite types still shown stay loaded with group …`); a return
without that line had nothing left counting. The game's exit and a device reset unload as before,
and at the first menu no in-game sprite has shown yet, so nothing changes there.

## What else does a return forget?

The process keeps a few things that only its start sets, and a return makes them as a fresh start
has them:

- **The achievements the last campaign unlocked** (`+0x50` of the achievements manager). A new
  campaign's start empties only its lists of possible achievements, and nothing else empties this
  one, so a new campaign's saves would carry them as `completed_achievements`.
- **The country a loaded save's player must have** (`+0x80` of the achievements manager). It is
  `---` at start-up; reading the Continue game record writes the save's country there only when it
  finds the record. A return sets it back before it reads the record.
- **The cloud save flag** (`+0x7481` of the game state). An ironman start and a cloud save's load
  set it, and the ironman exit save reads it to pick the cloud over the disk. Without the reset, a
  local ironman save loaded after a cloud campaign wrote its exit save to the cloud.

These, and giving back the heap's free pages, follow
[EU4 Harmony](https://github.com/KisinTheFlame/eu4-harmony) (MIT), checked against eu4.exe in the
lab.

## What comes from EU4 Menu Patch?

[EU4 Menu Patch](https://github.com/YozoraTempest/EU4-Menu-Patch) by VulonLok (MIT), version
0.1.4 at `7752efd`, gives Hamweard:

- where the game restarts, and what a campaign leaves behind: the Steam lobby, the minimap
  controller, pending diplomatic notifications and the Continue game record;
- the fix for the crash when the same save is loaded again;
- the clean-up sequence and the deferred world reset;
- the sites, functions and structure offsets it uses, and `src/menu_transition.hpp`.

Hamweard's own part is the Anvil plugin around it. The original needs an EU4DLL-style
`VERSION.dll` loader. Hamweard uses Anvil's `replace_block`, `swap_pointer` and hooks in place
of its hand-written stubs, near allocations and page protection, and `anvil.log` in place of
its own log, and adds the clean-up of the
[windows a campaign leaves behind](#why-are-a-campaigns-windows-destroyed).
