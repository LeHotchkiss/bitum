#ifndef BITUM_EVENT_API_H
#define BITUM_EVENT_API_H

#include <stdint.h>

namespace bitum {
    enum class EEvent : uint32_t {
        Null                    = 0,
        WindowResized           = 1,
        MouseMoved              = 2,
        KeyPressed              = 3
    };

    enum class EModifKey : uint32_t {
        LAlt                    = 0,
        RAlt                    = 1,
        LShift                  = 2,
        RShift                  = 3,
        LCtrl                   = 4,
        RCtrl                   = 5
    };

    struct SEvent {
        EEvent eventType;

        union {
            struct {
                uint32_t w,h;
                uint32_t fullscreen;
            } windowResizeEvent;

            struct {
                uint32_t x, y, dx, dy;
            } mouseMoveEvent;

            struct {
                uint32_t key;
                EModifKey modif;
                uint32_t down;
            } keyPressEvent;
        };
    };
}

#endif
