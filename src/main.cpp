#include <Geode/Geode.hpp>
#include <Geode/cocos/platform/CCApplication.h>
#include <algorithm>

#if defined(GEODE_IS_ANDROID)
#include <EGL/egl.h>
#include <Geode/modify/CCEGLView.hpp>
#endif

using namespace geode::prelude;

namespace {
    int64_t getTargetFPS() {
        const bool enabled = Mod::get()->getSettingValue<bool>("enabled");
        const auto configuredFPS = Mod::get()->getSettingValue<int64_t>("fps-limit");
        return enabled ? std::clamp<int64_t>(configuredFPS, 60, 1000) : 60;
    }

    void applyFPSLimit() {
#if defined(GEODE_IS_ANDROID)
        auto app = cocos2d::CCApplication::sharedApplication();
        if (!app) {
            log::warn("FPS Unlocker: Cocos application is not ready yet");
            return;
        }

        const auto fps = getTargetFPS();
        app->setAnimationInterval(1.0 / static_cast<double>(fps));
        log::info("FPS Unlocker: requested {} FPS; VSync will be disabled on the render thread", fps);
#endif
    }

#if defined(GEODE_IS_ANDROID)
    // EGL swap interval is bound to the current draw surface. Reapply it when
    // Android recreates the EGL surface/context, or when the setting changes.
    void applySwapInterval() {
        const bool enabled = Mod::get()->getSettingValue<bool>("enabled");
        const EGLint desiredInterval = enabled ? 0 : 1;

        const EGLDisplay display = eglGetCurrentDisplay();
        const EGLContext context = eglGetCurrentContext();
        const EGLSurface surface = eglGetCurrentSurface(EGL_DRAW);

        if (display == EGL_NO_DISPLAY || context == EGL_NO_CONTEXT || surface == EGL_NO_SURFACE) {
            return;
        }

        static EGLDisplay lastDisplay = EGL_NO_DISPLAY;
        static EGLContext lastContext = EGL_NO_CONTEXT;
        static EGLSurface lastSurface = EGL_NO_SURFACE;
        static EGLint lastInterval = -1;

        if (display == lastDisplay &&
            context == lastContext &&
            surface == lastSurface &&
            desiredInterval == lastInterval) {
            return;
        }

        if (eglSwapInterval(display, desiredInterval) == EGL_TRUE) {
            lastDisplay = display;
            lastContext = context;
            lastSurface = surface;
            lastInterval = desiredInterval;
            log::info("FPS Unlocker: EGL swap interval set to {}", desiredInterval);
        } else {
            const EGLint error = eglGetError();
            log::warn("FPS Unlocker: eglSwapInterval({}) failed with EGL error 0x{:04X}",
                desiredInterval, static_cast<unsigned int>(error));
        }
    }
#endif
}

#if defined(GEODE_IS_ANDROID)
class $modify(FPSUnlockerEGLView, cocos2d::CCEGLView) {
    void swapBuffers() {
        // This runs immediately before the EGL buffer swap, while the game's
        // render thread owns the current EGL context and draw surface.
        applySwapInterval();
        cocos2d::CCEGLView::swapBuffers();
    }
};
#endif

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
