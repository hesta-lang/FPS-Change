#include <Geode/Geode.hpp>
#include <algorithm>
#include <Geode/cocos/platform/CCApplication.h>

using namespace geode::prelude;

namespace {
    void applyFPSLimit() {
#if defined(GEODE_IS_ANDROID)
        auto app = cocos2d::CCApplication::sharedApplication();
        if (!app) {
            log::warn("FPS Unlocker: Cocos application is not ready yet");
            return;
        }

        const bool enabled = Mod::get()->getSettingValue<bool>("enabled");
        const auto targetFPS = Mod::get()->getSettingValue<int64_t>("fps-limit");
        const auto fps = enabled ? std::clamp<int64_t>(targetFPS, 60, 1000) : 60;

        app->setAnimationInterval(1.0 / static_cast<double>(fps));
        log::info("FPS Unlocker: requested {} FPS", fps);
#endif
    }
}

$on_mod(Loaded) {
    Loader::get()->queueInMainThread([] {
        applyFPSLimit();
    });

    listenForSettingChanges<bool>("enabled", [](bool) {
        Loader::get()->queueInMainThread([] {
            applyFPSLimit();
        });
    });

    listenForSettingChanges<int64_t>("fps-limit", [](int64_t) {
        Loader::get()->queueInMainThread([] {
            applyFPSLimit();
        });
    });
}
