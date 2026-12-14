#include <Geode/binding/FLAlertLayer.hpp>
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
                    ck::logBind("unpause-level");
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
            this->defineEditorAction("build-mode", ck::CreateMode);
            this->defineEditorAction("edit-mode", ck::EditMode);
            this->defineEditorAction("delete-mode", ck::DeleteMode);
            this->defineEditorAction("rotate-ccw", ck::RotateCCW);
            this->defineEditorAction("rotate-cw", ck::RotateCW);
            this->defineEditorAction("flip-x", ck::FlipX);
            this->defineEditorAction("flip-y", ck::FlipY);
            this->defineEditorAction("delete", ck::DeleteSelected);
            this->defineEditorAction("undo", ck::Undo);
            this->defineEditorAction("redo", ck::Redo);
            this->defineEditorAction("deselect-all", ck::DeselectAll);
            this->defineEditorAction("copy", ck::Copy);
            this->defineEditorAction("paste", ck::Paste);
            this->defineEditorAction("copy-paste", ck::Duplicate);
            this->defineEditorAction("toggle-rotate", ck::Rotate);
            this->defineEditorAction("toggle-transform", ck::Transform);
            this->defineEditorAction("toggle-free-move", ck::FreeMove);
            this->defineEditorAction("toggle-swipe", ck::Swipe);
            this->defineEditorAction("toggle-snap", ck::Snap);
            this->defineEditorAction("playtest", ck::Playtest);
            this->defineKeybind("playback-music", [this](double timestamp) {
                if (this->isPlaytesting()) return;
                ck::logBind("playback-music");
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
            this->defineKeybind("next-layer", [this](bool repeat, double timestamp) {
                if (this->isPlaytesting()) return;
                ck::logBind("next-layer");
                this->keyDown(KEY_Right, timestamp);
            });
            this->defineKeybind("prev-layer", [this](bool repeat, double timestamp) {
                if (this->isPlaytesting()) return;
                ck::logBind("prev-layer");
                this->keyDown(KEY_Left, timestamp);
            });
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
            this->defineEditorAction("move-obj-left", ck::MoveLeft);
            this->defineEditorAction("move-obj-right", ck::MoveRight);
            this->defineEditorAction("move-obj-up", ck::MoveUp);
            this->defineEditorAction("move-obj-down", ck::MoveDown);
            this->defineEditorAction("move-obj-left-small", ck::MoveLeftSmall);
            this->defineEditorAction("move-obj-right-small", ck::MoveRightSmall);
            this->defineEditorAction("move-obj-up-small", ck::MoveUpSmall);
            this->defineEditorAction("move-obj-down-small", ck::MoveDownSmall);
            this->defineEditorAction("lock-preview", ck::PreviewLock);
            this->defineEditorAction("unlock-preview", ck::PreviewUnlock);
            this->defineEditorAction("toggle-preview-mode", ck::PreviewMode);
            this->defineEditorAction("toggle-particle-icons", ck::ParticleIcons);
            this->defineEditorAction("toggle-editor-hitboxes", ck::ShowHitboxes);
            this->defineEditorAction("toggle-hide-invisible", ck::HideInvisible);
            this->defineEditorAction("toggle-link-controls", ck::LinkMode);
            this->defineEditorAction("toggle-trace-in", ck::TraceIn);
            this->defineEditorAction("toggle-trace-out", ck::TraceOut);
            for (size_t i = 0; i < 10; i += 1) {
                this->defineEditorAction(fmt::format("save-editor-position-{}", i), ck::SavePos(i));
                this->defineEditorAction(fmt::format("load-editor-position-{}", i), ck::LoadPos(i));
            }
            this->defineKeybind("pan-editor", [this, lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode != PlaybackMode::Playing) {
                    ck::logBind("pan-editor");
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

    // Run the same action that the game runs for this editor key.
    bool runGameAction(int action, double timestamp, char const* bind) {
        bool handled = this->handleAction(action, true, timestamp);
        if (!handled) {
            log::debug("[binds] {}: GD did not handle action {}", bind, action);
        }
        return handled;
    }

    void defineEditorAction(std::string id, int action) {
        auto name = id;
        this->defineKeybind(std::move(id), [this, action, name = std::move(name)](double timestamp) {
            // no editing while the level is running in the editor
            if (this->isPlaytesting()) return;

            ck::logBind(name);
            this->runGameAction(action, timestamp, name.c_str());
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
