#if defined(TIN_ENTRY_POINT)
    #error Entry point must be included only once!
#endif

#define TIN_ENTRY_POINT

#include "Tin/Core/Application.hpp"

// Entry point
int main() {
    std::unique_ptr<Tin::Application> app = Tin::CreateApplication();
    app->Run();

    return 0;
}

// Windows entry point
#if defined(TIN_PLATFORM_WINDOWS) && defined(TIN_DIST)

#include <windows.h>

int WinMain(HINSTANCE /*hInstance*/, HINSTANCE /*hPrevInstance*/, LPSTR /*lpCmdLine*/, int /*nShowCmd*/) {
    main();
}

#endif
