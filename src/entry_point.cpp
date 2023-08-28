#include "platform/platform.hpp"
#include "ekg/ekg.hpp"

int32_t main(int32_t, char**) {
    mumuzinho::application.win_api_controller.check_and_solve_mu_state();

    mumuzinho::memory_input_info input_info {
        .p_description = "PTS remain",
        .address = 4893274 // fake 
    };

    mumuzinho::memory_output_info output_info {};
    mumuzinho::application.win_api_controller.read_memory_output(&input_info, &output_info);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetSwapInterval(1);

    mumuzinho::application.p_sdl_root = SDL_CreateWindow("mumuzinho",
                                                         SDL_WINDOWPOS_CENTERED,
                                                         SDL_WINDOWPOS_CENTERED,
                                                         400, 400, SDL_WINDOW_OPENGL);

    SDL_GLContext sdl_gl_context {SDL_GL_CreateContext(mumuzinho::application.p_sdl_root)};

    glewExperimental = GL_TRUE;
    glewInit();

    ekg::runtime ekg_runtime {};
    ekg::init(&ekg_runtime, mumuzinho::application.p_sdl_root, "./ARIALUNI.TTF");

    ekg::frame("oi", {0, 0}, {400, 400});
    ekg::label("Welcome to Mumuzinho <3", ekg::dock::fill)->set_text_align(ekg::dock::center);
    ekg::button("Inject", ekg::dock::fill | ekg::dock::next)->set_text_align(ekg::dock::center);
    ekg::pop_group();

    while (mumuzinho::application.mainloop) {
        while (SDL_PollEvent(&mumuzinho::application.sdl_event)) {
            if (mumuzinho::application.sdl_event.type == SDL_QUIT) {
                mumuzinho::application.mainloop = false;
            }

            ekg::event(mumuzinho::application.sdl_event);
        }

        ekg::update();
        ekg::render();

        SDL_GL_SwapWindow(mumuzinho::application.p_sdl_root);
        SDL_Delay(16);
    }

    mumuzinho::application.win_api_controller.close_mu_handle();

    return 0;
}