#define WIN32_LEAN_AND_MEAN
#include <windows.h>

bool nativeClientAnimationEnabled() {
    BOOL enabled = TRUE;
    return !SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0) || enabled != FALSE;
}
