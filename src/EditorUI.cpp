#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJKeybindManager.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

#include "Actions.hpp"

using namespace geode::prelude;

struct $modify(EditorPauseLayer) {
    void customSetup() {
        EditorPauseLayer::customSetup();

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "unpause-level"),
            [this](Keybind const& id, bool down, bool repeat, double timestamp) {
                // fix for spacebar crash on mac (robtop use after free)
                auto ref = Ref(this);
                if (!repeat && down) {
                    this->onResume(nullptr);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }
};

struct $modify(EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel))
            return false;

        // keep the UI alive until the main thread runs this
        auto self = Ref(this);
        Loader::get()->queueInMainThread([this, lel, self] {
            this->defineKeybind("move-left-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-left-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineEditorAction("build-mode", ck::CreateMode, KEY_One);
            this->defineEditorAction("edit-mode", ck::EditMode, KEY_Two);
            this->defineEditorAction("delete-mode", ck::DeleteMode, KEY_Three);
            this->defineEditorAction("rotate-ccw", ck::RotateCCW, KEY_Q);
            this->defineEditorAction("rotate-cw", ck::RotateCW, KEY_E);
            this->defineEditorAction("flip-x", ck::FlipX, KEY_Q, KeyboardModifier::Alt);
            this->defineEditorAction("flip-y", ck::FlipY, KEY_E, KeyboardModifier::Alt);
            this->defineEditorAction("delete", ck::DeleteSelected, KEY_Delete);
            this->defineEditorAction("undo", ck::Undo, KEY_Z, KeyboardModifier::Control);
            this->defineEditorAction("redo", ck::Redo, KEY_Z, KeyboardModifier::Control | KeyboardModifier::Shift);
            this->defineEditorAction("deselect-all", ck::DeselectAll, KEY_D, KeyboardModifier::Alt);
            this->defineEditorAction("copy", ck::Copy, KEY_C, KeyboardModifier::Control);
            this->defineEditorAction("paste", ck::Paste, KEY_V, KeyboardModifier::Control);
            this->defineEditorAction("copy-paste", ck::Duplicate, KEY_D, KeyboardModifier::Control);
            this->defineEditorAction("toggle-rotate", ck::Rotate, KEY_R);
            this->defineEditorAction("toggle-transform", ck::Transform, KEY_T, KeyboardModifier::Control);
            this->defineEditorAction("toggle-free-move", ck::FreeMove, KEY_F);
            this->defineEditorAction("toggle-swipe", ck::Swipe, KEY_T);
            this->defineEditorAction("toggle-snap", ck::Snap, KEY_G);
            this->defineEditorAction("playtest", ck::Playtest, KEY_Enter);
            this->defineKeybind("playback-music", [this](double timestamp) {
                if (this->isPlaytesting()) return;
                // RobTop broke Ctrl+Enter in 2.2, so call the menu function
                // directly like the old version did
                EditorUI::onPlayback(nullptr);
            });
            this->defineKeybind("prev-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                if (!m_tabsArray) return;
                auto t = m_selectedTab - 1;
                if (t < 0) {
                    t = m_tabsArray->count() - 1;
                }
                this->selectBuildTab(t);
            });
            this->defineKeybind("next-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                if (!m_tabsArray) return;
                auto t = m_selectedTab + 1;
                if (t > static_cast<int>(m_tabsArray->count() - 1)) {
                    t = 0;
                }
                this->selectBuildTab(t);
            });
            this->defineEditorAction("next-layer", ck::GroupUp, KEY_Right);
            this->defineEditorAction("prev-layer", ck::GroupDown, KEY_Left);
            this->defineKeybind("scroll-up", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, 10.f });
            });
            this->defineKeybind("scroll-down", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, -10.f });
            });
            this->defineKeybind("zoom-in", [this](bool repeat, double timestamp) {
                this->zoomIn(nullptr);
            });
            this->defineKeybind("zoom-out", [this](bool repeat, double timestamp) {
                this->zoomOut(nullptr);
            });
            this->defineEditorAction("move-obj-left", ck::MoveLeft, KEY_A);
            this->defineEditorAction("move-obj-right", ck::MoveRight, KEY_D);
            this->defineEditorAction("move-obj-up", ck::MoveUp, KEY_W);
            this->defineEditorAction("move-obj-down", ck::MoveDown, KEY_S);
            this->defineEditorAction("move-obj-left-small", ck::MoveLeftSmall, KEY_A, KeyboardModifier::Shift);
            this->defineEditorAction("move-obj-right-small", ck::MoveRightSmall, KEY_D, KeyboardModifier::Shift);
            this->defineEditorAction("move-obj-up-small", ck::MoveUpSmall, KEY_W, KeyboardModifier::Shift);
            this->defineEditorAction("move-obj-down-small", ck::MoveDownSmall, KEY_S, KeyboardModifier::Shift);
            this->defineEditorAction("lock-preview", ck::PreviewLock, KEY_F1);
            this->defineEditorAction("unlock-preview", ck::PreviewUnlock, KEY_F2);
            this->defineEditorAction("toggle-preview-mode", ck::PreviewMode, KEY_F3);
            this->defineEditorAction("toggle-particle-icons", ck::ParticleIcons, KEY_F4);
            this->defineEditorAction("toggle-editor-hitboxes", ck::ShowHitboxes, KEY_F5);
            this->defineEditorAction("toggle-hide-invisible", ck::HideInvisible, KEY_F6);
            this->defineEditorAction("toggle-link-controls", ck::LinkMode, KEY_F7);
            this->defineEditorAction("toggle-trace-in", ck::TraceIn, KEY_F8);
            this->defineEditorAction("toggle-trace-out", ck::TraceOut, KEY_F9);
            for (size_t i = 0; i < 10; i += 1) {
                auto key = static_cast<enumKeyCodes>(KEY_Zero + i);
                this->defineEditorAction(fmt::format("save-editor-position-{}", i), ck::SavePos(i), key, KeyboardModifier::Control);
                this->defineEditorAction(fmt::format("load-editor-position-{}", i), ck::LoadPos(i), key, KeyboardModifier::Alt);
            }
            this->defineKeybind("pan-editor", [this, lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode != PlaybackMode::Playing) {
                    if (!this->handleAction(ck::Spacebar, down, timestamp)) {
                        if (down) {
                            this->keyDown(KEY_Space, timestamp);
                        } else {
                            this->keyUp(KEY_Space, timestamp);
                        }
                    }
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
         });

        return true;
    }

    void transformObjectCall(EditCommand p0) {
        return EditorUI::transformObjectCall(p0);
    }

    void moveObjectCall(EditCommand p0) {
        return EditorUI::moveObjectCall(p0);
    }

    // GD 2.209 sends key presses as actions, so the old "last keyboard
    // delegate" check always failed and blocked every bind. Only a text input
    // or an alert should block editor binds now.
    bool isTopLevel() {
        if (CCIMEDispatcher::sharedDispatcher()->hasDelegate()) return false;

        auto hasEditorPause = [](CCNode* node) {
            return node != nullptr && node->getChildByType<EditorPauseLayer>(0) != nullptr;
        };
        auto scene = CCDirector::get()->getRunningScene();
        if (hasEditorPause(scene) || hasEditorPause(this) || hasEditorPause(LevelEditorLayer::get())) return false;

        if (scene && scene->getChildByType<FLAlertLayer>(0)) return false;
        if (this->getChildByType<FLAlertLayer>(0)) return false;

        return true;
    }

    bool isPlaytesting() {
        auto lel = LevelEditorLayer::get();
        return lel != nullptr && lel->m_playbackMode == PlaybackMode::Playing;
    }

    // In 2.209 the editor gets shortcuts from handleAction, not keyDown. First
    // run the action(s) the game itself uses for the vanilla key. If none
    // works, pass the key to EditorUI::keyDown with the vanilla modifiers.
    void runFallbackKey(enumKeyCodes key, double timestamp, KeyboardModifier modifiers) {
        bool ctrl = modifiers & KeyboardModifier::Control;
        bool alt = modifiers & KeyboardModifier::Alt;
        bool shift = modifiers & KeyboardModifier::Shift;

        if (auto keybinds = GJKeybindManager::sharedState()) {
            for (int action : keybinds->actionsForKey(key, ctrl, alt, shift)) {
                if (this->handleAction(action, true, timestamp)) {
                    return;
                }
            }
        }

        auto dispatcher = CCKeyboardDispatcher::get();
        if (!dispatcher) return;

        auto oldAlt = dispatcher->m_bAltPressed;
        auto oldShift = dispatcher->m_bShiftPressed;
        auto oldCtrl = dispatcher->m_bControlPressed;
        auto oldCmd = dispatcher->m_bCommandPressed;
        dispatcher->m_bAltPressed = alt;
        dispatcher->m_bShiftPressed = shift;
        dispatcher->m_bControlPressed = ctrl;
        dispatcher->m_bCommandPressed = modifiers & KeyboardModifier::Super;
        this->keyDown(key, timestamp);
        dispatcher->m_bAltPressed = oldAlt;
        dispatcher->m_bShiftPressed = oldShift;
        dispatcher->m_bControlPressed = oldCtrl;
        dispatcher->m_bCommandPressed = oldCmd;
    }

    // Run the same action that the game runs for this editor key. If the game
    // ignores the action, use the vanilla key so the bind still works.
    bool runEditorAction(
        int action, enumKeyCodes fallbackKey, double timestamp, char const* bind,
        KeyboardModifier modifiers = KeyboardModifier::None
    ) {
        bool handled = this->handleAction(action, true, timestamp);
        if (!handled) {
            log::debug("[binds] {}: GD did not handle action {}, using the key", bind, action);
            this->runFallbackKey(fallbackKey, timestamp, modifiers);
        }
        return handled;
    }

    void defineEditorAction(
        std::string id, int action, enumKeyCodes fallbackKey,
        KeyboardModifier modifiers = KeyboardModifier::None
    ) {
        auto name = id;
        this->defineKeybind(std::move(id), [this, action, fallbackKey, modifiers, name = std::move(name)](double timestamp) {
            // no editing while the level is running in the editor
            if (this->isPlaytesting()) return;

            this->runEditorAction(action, fallbackKey, timestamp, name.c_str(), modifiers);
        });
    }

    void defineKeybind(std::string id, CopyableFunction<bool(bool, bool, double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (!isTopLevel()) return false;
                return callback(down, repeat, timestamp);
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(bool, double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;

                    callback(repeat, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (!repeat && down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;

                    callback(timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }
};
