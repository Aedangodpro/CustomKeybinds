#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GJDropDownLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/UILayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/SimpleAxisLayout.hpp>
#include <Geode/utils/cocos.hpp>

#include "Actions.hpp"

using namespace geode::prelude;

static void addBindSprites(CCNodeRGBA* target, const char* action) {
    if (target == nullptr) return;
    target->removeAllChildren();

    auto bindContainer = CCNode::create();
    bool first = true;
    for (auto& bind : Mod::get()->getSettingValue<std::vector<Keybind>>(action)) {
        if (!first) {
            auto separator = CCLabelBMFont::create("/", "bigFont.fnt");
            separator->setScale(.8f);
            separator->setOpacity(target->getOpacity());
            bindContainer->addChild(separator);
        }
        first = false;
        auto label = bind.createNode();
        if (auto text = typeinfo_cast<CCLabelBMFont*>(label)) {
            text->setFntFile("bigFont.fnt");
        }
        label->setScale(.8f);
        if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(label)) {
            rgba->setOpacity(target->getOpacity());
        }
        bindContainer->addChild(label);
    }
    bindContainer->setID("binds"_spr);
    bindContainer->setContentSize({
        target->getScaledContentWidth(), 40.f
    });
    bindContainer->setLayout(SimpleRowLayout::create()->setMainAxisScaling(AxisScaling::ScaleDown));
    bindContainer->setAnchorPoint({ .5f, .5f });
    bindContainer->setPosition(target->getContentWidth() / 2, -1.f);
    target->addChild(bindContainer);
}

struct $modify(PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "unpause-level"),
            [this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                auto ref = Ref(this);

                if (repeat || !down) {
                    return ListenerResult::Propagate;
                }

                // Remove any popups (looking at you, confirm exit)
                CCScene* active = CCDirector::sharedDirector()->getRunningScene();
                if (auto alert = active->getChildByType<FLAlertLayer>(0)) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("unpause-level");
                this->onResume(nullptr);

                return ListenerResult::Stop;
            }
        );

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "exit-level"),
            [this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                auto ref = Ref(this);

                if (!repeat && down) {
                    ck::logBind("exit-level");
                    this->onQuit(nullptr);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "practice-level"),
            [this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                auto ref = Ref(this);

                if (!repeat && down) {
                    ck::logBind("practice-level");
                    if(PlayLayer::get() && PlayLayer::get()->m_isPracticeMode) {
                        this->onNormalMode(nullptr);
                    } else {
                        this->onPracticeMode(nullptr);
                    }
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }
};

struct $modify(UILayer) {
    bool isEditorPlaytest() {
        if (m_editorPlaytest) return true;
        auto lel = LevelEditorLayer::get();
        return lel != nullptr && lel->m_playbackMode == PlaybackMode::Playing;
    }

    bool isCurrentPlayLayer() {
        return m_gameLayer != nullptr && m_gameLayer == PlayLayer::get();
    }

    bool isPaused() {
        // a stale UILayer from an old level must not send input
        if (!this->isCurrentPlayLayer()) return true;

        auto hasPauseMenu = [](CCNode* node) {
            return node != nullptr
                && (node->getChildByType<PauseLayer>(0) != nullptr
                    || node->getChildByType<GJDropDownLayer>(0) != nullptr);
        };
        return hasPauseMenu(PlayLayer::get()) || hasPauseMenu(CCScene::get());
    }

    // GD 2.209 runs key presses through handleAction. Call the same function so
    // a bind does exactly what the game does for the same action.
    bool runAction(int action, bool down, double timestamp, char const* bind) {
        bool handled = this->handleAction(action, down, timestamp);
        if (!handled) {
            log::debug("[binds] {}: GD did not handle action {}", bind, action);
        }
        return handled;
    }

    // Some gameplay actions only work with the Quick Keys option on. Turn it
    // on for the call and put it back, like the old key replay did.
    bool runActionQuickKeys(int action, bool down, double timestamp, char const* bind) {
        auto gm = GameManager::sharedState();
        bool quickKeys = gm->getGameVariable("0163");
        if (!quickKeys) {
            gm->setGameVariable("0163", true);
        }
        bool handled = this->runAction(action, down, timestamp, bind);
        if (!quickKeys) {
            gm->setGameVariable("0163", false);
        }
        return handled;
    }

    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer))
            return false;

        // delay by a single frame
        geode::Loader::get()->queueInMainThread([this, self = Ref(this)] {

            this->defineKeybind("jump-p1", [this](bool down, bool repeat, double timestamp) {
                if (repeat || (this->isPaused() && !this->isEditorPlaytest())) {
                    return ListenerResult::Propagate;
                }

                // commenting this out might technically be a cheat but ppl are haters
                /*if ((down && m_p1Jumping) || (!down && !m_p1Jumping)) {
                    return ListenerResult::Stop;
                }*/

                ck::logBind("jump-p1");
                this->runAction(ck::Player1Jump, down, timestamp, "jump-p1");
                return ListenerResult::Stop;
            });
            this->defineKeybind("jump-p2", [this](bool down, bool repeat, double timestamp) {
                if (repeat || (this->isPaused() && !this->isEditorPlaytest())) {
                    return ListenerResult::Propagate;
                }

                // commenting this out might technically be a cheat but ppl are haters
                /*if ((down && m_p2Jumping) || (!down && !m_p2Jumping)) {
                    return ListenerResult::Stop;
                }*/

                ck::logBind("jump-p2");
                this->runAction(ck::Player2Jump, down, timestamp, "jump-p2");
                return ListenerResult::Stop;
            });

            // do not do anything in the editor
            if (!PlayLayer::get()) return;

            this->defineKeybind("place-checkpoint", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("place-checkpoint");
                this->runAction(ck::PlaceCheckpoint, down, timestamp, "place-checkpoint");
                return ListenerResult::Stop;
            });
            this->defineKeybind("delete-checkpoint", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("delete-checkpoint");
                this->runAction(ck::DeleteCheckpoint, down, timestamp, "delete-checkpoint");
                return ListenerResult::Stop;
            });
            this->defineKeybind("pause-level", [this](bool down, bool repeat, double timestamp) {
                if (!repeat && down && this->isCurrentPlayLayer() && !this->isPaused()) {
                    ck::logBind("pause-level");
                    PlayLayer::get()->pauseGame(true);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("restart-level", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused() || !this->isCurrentPlayLayer()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("restart-level");
                this->runActionQuickKeys(ck::Retry, down, timestamp, "restart-level");
                return ListenerResult::Stop;
            });
            this->defineKeybind("full-restart-level", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused() || !this->isCurrentPlayLayer()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("full-restart-level");
                this->runActionQuickKeys(ck::FullReset, down, timestamp, "full-restart-level");
                return ListenerResult::Stop;
            });
            this->defineKeybind("move-left-p1", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("move-left-p1");
                this->runAction(ck::Player1Left, down, timestamp, "move-left-p1");
                return ListenerResult::Stop;
            });
            this->defineKeybind("move-right-p1", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("move-right-p1");
                this->runAction(ck::Player1Right, down, timestamp, "move-right-p1");
                return ListenerResult::Stop;
            });
            this->defineKeybind("move-left-p2", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("move-left-p2");
                this->runAction(ck::Player2Left, down, timestamp, "move-left-p2");
                return ListenerResult::Stop;
            });
            this->defineKeybind("move-right-p2", [this](bool down, bool repeat, double timestamp) {
                if (repeat || this->isPaused()) {
                    return ListenerResult::Propagate;
                }
                ck::logBind("move-right-p2");
                this->runAction(ck::Player2Right, down, timestamp, "move-right-p2");
                return ListenerResult::Stop;
            });
            this->defineKeybind("toggle-hitboxes", [this](bool down, bool repeat, double timestamp) {
                if (!repeat && down && this->isCurrentPlayLayer() && !this->isPaused()) {
                    ck::logBind("toggle-hitboxes");
                    this->runActionQuickKeys(ck::TogglePracticeHitboxes, true, timestamp, "toggle-hitboxes");
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            // display practice mode button keybinds
            if (auto menu = this->getChildByID("checkpoint-menu")) {
                if (auto add = typeinfo_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("add-checkpoint-button"))) {
                    addBindSprites(
                        typeinfo_cast<CCNodeRGBA*>(add->getNormalImage()),
                        "place-checkpoint"
                    );
                }
                if (auto rem = typeinfo_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("remove-checkpoint-button"))) {
                    addBindSprites(
                        typeinfo_cast<CCNodeRGBA*>(rem->getNormalImage()),
                        "delete-checkpoint"
                    );
                }
            }
        });

        return true;
    }

    void defineKeybind(std::string id, CopyableFunction<bool(bool, bool, double)> callback) {
        // the UILayer lives as long as the level, so the listener can go here
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback)](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                return callback(down, repeat, timestamp);
            }
        );
    }

};
