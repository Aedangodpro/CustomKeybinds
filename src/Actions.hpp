#pragma once

#include <Geode/Enums.hpp>

// Geometry Dash 2.209 turns key presses into integer actions and calls
// UILayer::handleAction (gameplay) or EditorUI::handleAction (editor).
// GJActionID in Geode's 2.2091 bindings is the full vanilla action list, so
// every alias below uses the official number instead of a local copy.
namespace ck {
    // Gameplay actions.
    constexpr int Player1Jump = static_cast<int>(GJActionID::Player1Jump);
    constexpr int Player2Jump = static_cast<int>(GJActionID::Player2Jump);
    constexpr int Player1Left = static_cast<int>(GJActionID::Player1Left);
    constexpr int Player1Right = static_cast<int>(GJActionID::Player1Right);
    constexpr int Player2Left = static_cast<int>(GJActionID::Player2Left);
    constexpr int Player2Right = static_cast<int>(GJActionID::Player2Right);
    constexpr int PlaceCheckpoint = static_cast<int>(GJActionID::PlaceCheckpoint);
    constexpr int DeleteCheckpoint = static_cast<int>(GJActionID::DeleteCheckpoint);
    constexpr int Retry = static_cast<int>(GJActionID::Retry);
    constexpr int FullReset = static_cast<int>(GJActionID::FullReset);
    constexpr int TogglePracticeHitboxes = static_cast<int>(GJActionID::TogglePracticeHitboxes);

    // Editor actions.
    constexpr int Undo = static_cast<int>(GJActionID::Undo);
    constexpr int Redo = static_cast<int>(GJActionID::Redo);
    constexpr int Copy = static_cast<int>(GJActionID::Copy);
    constexpr int Paste = static_cast<int>(GJActionID::Paste);
    constexpr int Duplicate = static_cast<int>(GJActionID::Duplicate);
    constexpr int DeselectAll = static_cast<int>(GJActionID::DeselectAll);
    constexpr int CreateMode = static_cast<int>(GJActionID::CreateMode);
    constexpr int EditMode = static_cast<int>(GJActionID::EditMode);
    constexpr int DeleteMode = static_cast<int>(GJActionID::DeleteMode);
    constexpr int DeleteSelected = static_cast<int>(GJActionID::DeleteSelected);
    constexpr int Transform = static_cast<int>(GJActionID::Transform);
    constexpr int FlipX = static_cast<int>(GJActionID::FlipX);
    constexpr int FlipY = static_cast<int>(GJActionID::FlipY);
    constexpr int RotateCCW = static_cast<int>(GJActionID::RotateCCW);
    constexpr int RotateCW = static_cast<int>(GJActionID::RotateCW);
    constexpr int MoveLeft = static_cast<int>(GJActionID::MoveLeft);
    constexpr int MoveRight = static_cast<int>(GJActionID::MoveRight);
    constexpr int MoveUp = static_cast<int>(GJActionID::MoveUp);
    constexpr int MoveDown = static_cast<int>(GJActionID::MoveDown);
    constexpr int MoveLeftSmall = static_cast<int>(GJActionID::MoveLeftSmall);
    constexpr int MoveRightSmall = static_cast<int>(GJActionID::MoveRightSmall);
    constexpr int MoveUpSmall = static_cast<int>(GJActionID::MoveUpSmall);
    constexpr int MoveDownSmall = static_cast<int>(GJActionID::MoveDownSmall);
    constexpr int Rotate = static_cast<int>(GJActionID::Rotate);
    constexpr int FreeMove = static_cast<int>(GJActionID::FreeMove);
    constexpr int Swipe = static_cast<int>(GJActionID::Swipe);
    constexpr int Snap = static_cast<int>(GJActionID::Snap);
    constexpr int PreviewLock = static_cast<int>(GJActionID::PreviewLock);
    constexpr int PreviewUnlock = static_cast<int>(GJActionID::PreviewUnlock);
    constexpr int PreviewMode = static_cast<int>(GJActionID::PreviewMode);
    constexpr int ParticleIcons = static_cast<int>(GJActionID::ParticleIcons);
    constexpr int ShowHitboxes = static_cast<int>(GJActionID::ShowHitboxes);
    constexpr int HideInvisible = static_cast<int>(GJActionID::HideInvisible);
    constexpr int LinkMode = static_cast<int>(GJActionID::LinkMode);
    constexpr int TraceIn = static_cast<int>(GJActionID::TraceIn);
    constexpr int TraceOut = static_cast<int>(GJActionID::TraceOut);
    constexpr int GroupUp = static_cast<int>(GJActionID::GroupUp);
    constexpr int GroupDown = static_cast<int>(GJActionID::GroupDown);
    constexpr int Playtest = static_cast<int>(GJActionID::Playtest);
    // Space acts as a modifier in the editor.
    constexpr int Spacebar = static_cast<int>(GJActionID::Spacebar);

    // Save and load editor position use one action per slot.
    constexpr int SavePos(int slot) {
        return static_cast<int>(GJActionID::SavePos0) + slot;
    }
    constexpr int LoadPos(int slot) {
        return static_cast<int>(GJActionID::LoadPos0) + slot;
    }
    static_assert(SavePos(0) == static_cast<int>(GJActionID::SavePos0));
    static_assert(SavePos(9) == static_cast<int>(GJActionID::SavePos9));
    static_assert(LoadPos(0) == static_cast<int>(GJActionID::LoadPos0));
    static_assert(LoadPos(9) == static_cast<int>(GJActionID::LoadPos9));
}
