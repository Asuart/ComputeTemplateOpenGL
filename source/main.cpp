#include <cstdint>
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include "Config.h"
#include "Application.h"

int32_t main(int argc, char** argv) {
    Config::SetApplicationPath(argv[0]);
    Application* app = new Application("Compute Program", { 1280, 720 });
    app->Start();
    return 0;
}
