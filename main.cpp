#include <unistd.h>
#include "zgame/game/main_game.h"

int main()
{
    // shaders, models and textures are found from the build folder
    chdir(SDL_GetBasePath());

    App* app = new App();
    AppInfo info;
    info.size_x = 820;
    info.size_y = 620;
    app->init(info);

    MainGame* game = new MainGame();
    game->init(app);

    while(!app->on_quit()) {
        app->begin();
        app->clear(glm::vec4(0.2));
        game->update(app);
        app->end();
    }

    delete game;
    delete app;
    return 0;
}