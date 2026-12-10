// From EU4 Menu Patch (https://github.com/YozoraTempest/EU4-Menu-Patch),
// MIT License, Copyright (c) 2026 VulonLok. See LICENSE.
#pragma once

#include <algorithm>
#include <cstdint>

namespace hamweard {

// The world's potential corruption flag after a return. The game sets it to 1 when
// the player enters single player and keeps it through reset_game: it is what
// asks for a restart before multiplayer, so 1 stays. reset_game turns every other
// non-zero reason into 1, and only -nudge's own reason (2) needs putting back.
constexpr std::uint32_t corruption_after_return(std::uint32_t after_reset, std::uint32_t before_return) noexcept {
    return after_reset == 1 && before_return > 1 ? before_return : after_reset;
}

// Stock, a process that has played never reaches the menu: every way back restarts.
// The game's own check does not stop a click either, because the update that
// disables the Multiplayer button then enables every menu button. So after a
// return the click stops here, and the button's tooltip gives the game's reason.
constexpr bool multiplayer_needs_restart(bool returned, std::uint32_t corruption) noexcept {
    return returned && corruption != 0;
}

// multiplayer_availability's "restart first", the only answer that shows the reason.
constexpr int multiplayer_must_restart = 5;

// The game answers that only with a Paradox session, so without one (GOG without
// an account, lab) the click stopped with no word. Another reason the game
// already gives stays: only "available" turns into "restart first".
constexpr int multiplayer_availability(int stock, bool returned, std::uint32_t corruption) noexcept {
    return stock == 0 && multiplayer_needs_restart(returned, corruption) ? multiplayer_must_restart : stock;
}

// A world reset does not give all its memory back, and a big mod loses tens of MB
// each time (lab: 66 MB with Anbennar). So a return with less than this left of
// the system's commit limit restarts the game: the memory comes back, and a
// reset cannot fail halfway.
constexpr std::uint64_t min_commit_for_return = 1ull << 30;

constexpr bool enough_memory_for_return(std::uint64_t commit_available) noexcept {
    return commit_available >= min_commit_for_return;
}

// Why a return has to be the game's own restart, or null when it does not.
// `shift`: the player held Shift on the click that left, and asked for the
// stock restart (a fresh process before multiplayer, a mod's files read again).
constexpr const char* restart_reason(bool shift, bool multiplayer, std::uint64_t commit_available) noexcept {
    if (shift) return "with Shift held";
    if (multiplayer) return "in a multiplayer session";
    if (!enough_memory_for_return(commit_available)) return "with too little memory left";
    return nullptr;
}

// Whether a sprite type's unload is skipped: inside a group's unload (the main
// menu's constructor unloading the in-game group), a lazily loaded type (`lazy` 1)
// that sprites still show (`shown` above 0) keeps its texture, which the last of
// them releases when it hides. Any other unload runs as the game has it.
constexpr bool sprite_type_stays_loaded(bool unloading_group, std::uint8_t lazy, std::int32_t shown) noexcept {
    return unloading_group && lazy == 1 && shown > 0;
}

// The intro time a returned main menu starts from, so that its first frame is past
// both the map's fade-in from black (`fade_in_done`) and the moment the loading
// screen's marks slide off (`gui_start_move`): the menu then lets the loading screen
// go and opens its first page at once. A define a mod made odd counts as 0.
inline float intro_time_past(float fade_in_done, float gui_start_move) noexcept {
    const auto usable = [](float value) { return value == value && value >= 0.0f && value < 1.0e6f ? value : 0.0f; };
    const float target = std::max(usable(fade_in_done), usable(gui_start_move));
    return std::max(target + 1.0f, target * 1.01f);
}

// Whether a reset_game needs the validation of Hamweard's return (hamweard#88): it
// reloads the history (keep_history false), Hamweard is not reloading it itself,
// the game is not in a multiplayer session, and the current idler does not ask
// for the validation (the frontend's does not). Both questions are callables,
// asked in that order and only when needed, as the hook asks the game.
template <class Multiplayer, class IdlerValidates>
constexpr bool reset_needs_validation(bool keep_history, bool already_reloading, Multiplayer&& multiplayer,
                                      IdlerValidates&& idler_validates) {
    return !keep_history && !already_reloading && !multiplayer() && !idler_validates();
}

// Whose reset_game the plugin frees the lost memory around, for the log; null for
// none. Hamweard's own reset of a return (`own`) frees around its call already.
// The others are the game's: when a save loads inside a campaign, and on the
// country selection screen once a save was picked there (one that
// reset_needs_validation asks for).
constexpr const char* freed_game_reset(bool own, bool load_in_campaign, bool on_frontend) noexcept {
    if (own) return nullptr;
    if (load_in_campaign) return "a save loads";
    if (on_frontend) return "a reset on the frontend";
    return nullptr;
}

// SetNextIdler hands the new idler over on a later frame. The world is reset
// only after that hand-over has destroyed the outgoing idler: once the menu is
// both the updating and the current idler and nothing is queued after it.
class WorldResetGate {
    void* app_ = nullptr;
    void* menu_ = nullptr;

public:
    void queue(void* app, void* menu) noexcept {
        app_ = app;
        menu_ = menu;
    }
    bool pending() const noexcept { return app_ != nullptr; }

    // Runs reset() once, when the hand-over is complete; disarms itself before
    // the call, so a reset that pumps messages or throws never runs twice.
    template <class Reset> bool run(void* app, void* updating, void* current, void* next, Reset&& reset) {
        if (!app_ || app != app_ || updating != menu_ || current != menu_ || next) return false;
        app_ = nullptr;
        menu_ = nullptr;
        reset();
        return true;
    }
};

}  // namespace hamweard
