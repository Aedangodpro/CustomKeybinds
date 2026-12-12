#pragma once

#include <Geode/loader/Log.hpp>
#include <string>
#include <string_view>
#include <unordered_set>

// Geometry Dash 2.209 no longer handles key presses in keyDown. The game turns
// a key into an integer action and calls UILayer::handleAction (gameplay) or
// EditorUI::handleAction (editor). These are the vanilla action IDs.
namespace ck {
    // Gameplay actions.
    constexpr int Player1Jump = 10001;
    constexpr int Player2Jump = 10002;
    constexpr int Player1Left = 10003;
    constexpr int Player1Right = 10004;
    constexpr int Player2Left = 10005;
    constexpr int Player2Right = 10006;
    constexpr int PlaceCheckpoint = 10007;
    constexpr int DeleteCheckpoint = 10008;
    constexpr int Retry = 10010;
    constexpr int FullReset = 10011;
    constexpr int TogglePracticeHitboxes = 10012;

    // Editor actions.
    constexpr int Undo = 20001;
    constexpr int Redo = 20002;
    constexpr int Copy = 20003;
    constexpr int Paste = 20004;
    constexpr int Duplicate = 20005;
    constexpr int DeselectAll = 20006;
    constexpr int CreateMode = 20027;
    constexpr int EditMode = 20028;
    constexpr int DeleteMode = 20029;
    constexpr int DeleteSelected = 20035;
    constexpr int Transform = 20036;
    constexpr int FlipX = 20037;
    constexpr int FlipY = 20038;
    constexpr int RotateCCW = 20039;
    constexpr int RotateCW = 20040;
    constexpr int MoveLeft = 20041;
    constexpr int MoveRight = 20042;
    constexpr int MoveUp = 20043;
    constexpr int MoveDown = 20044;
    constexpr int MoveLeftSmall = 20045;
    constexpr int MoveRightSmall = 20046;
    constexpr int MoveUpSmall = 20047;
    constexpr int MoveDownSmall = 20048;
    constexpr int Rotate = 20049;
    constexpr int FreeMove = 20050;
    constexpr int Swipe = 20051;
    constexpr int Snap = 20052;
    constexpr int Playback = 20053;
    constexpr int PreviewLock = 20054;
    constexpr int PreviewUnlock = 20055;
    constexpr int PreviewMode = 20056;
    constexpr int ParticleIcons = 20057;
    constexpr int ShowHitboxes = 20058;
    constexpr int HideInvisible = 20059;
    constexpr int LinkMode = 20060;
    constexpr int TraceIn = 20061;
    constexpr int TraceOut = 20062;
    constexpr int Playtest = 20068;
    // Space acts as a modifier in the editor.
    constexpr int Spacebar = 20069;

    // Save and load editor position use one action per slot.
    constexpr int SavePos(int slot) {
        return 20007 + slot;
    }
    constexpr int LoadPos(int slot) {
        return 20017 + slot;
    }

    // Print one line the first time a bind fires. This shows in the Geode log
    // that Geode delivers the bind, and which bind it is.
    inline void logBind(std::string_view id) {
        static std::unordered_set<std::string> seen;
        if (seen.emplace(id).second) {
            geode::log::info("Keybind '{}' is active", id);
        }
    }
}
