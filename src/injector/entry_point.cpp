#include "platform/platform.hpp"
#include "ekg/ekg.hpp"

void check_handler(std::string_view process_id_from_text_box, ekg::ui::label *&p_label_status) {
    bool is_number_unsafe {process_id_from_text_box.empty()};

    for (uint64_t it {}; it < process_id_from_text_box.size(); it++) {
        uint8_t u_char8 {static_cast<uint8_t>(process_id_from_text_box.at(it))};

        if (u_char8 < 48 || u_char8 > 57) {
            is_number_unsafe = true;
            break;
        }
    }

    if (is_number_unsafe) {
        p_label_status->set_text("Not viable process ID!");
        mumuzinho::log() << "Not viable process ID number '" << process_id_from_text_box << "'!";
        return;
    }

    uint64_t process_id {static_cast<uint64_t>(std::stoi(process_id_from_text_box.data()))};
    mumuzinho::log() << "Trying inject: " << process_id;

    if (process_id == mumuzinho::application.process_id) {
        return;
    }

    if (mumuzinho::win_api_controller::mu_process_state == mumuzinho::process_state::found) {
        mumuzinho::application.win_api_controller.close_mu_handle();
    }

    mumuzinho::application.process_id = process_id;
    mumuzinho::application.win_api_controller.check_and_solve_mu_state();
    
    std::string status {};
    switch (mumuzinho::win_api_controller::mu_process_state) {
    case mumuzinho::process_state::not_found:
        status += "Process '";
        status += process_id_from_text_box;
        status += "' not found!";
        break;
    case mumuzinho::process_state::found:
        status += "Process '";
        status += process_id_from_text_box;
        status += "' handler opened!";
        break;
    }

    p_label_status->set_text(status);
}

int32_t main(int32_t, char**) {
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

    auto p_label_title = ekg::label("Welcome to Mumuzinho <3", ekg::dock::fill);
    p_label_title->set_text_align(ekg::dock::center);
    p_label_title->set_font_size(ekg::font::big);

    auto p_label_status = ekg::label("Nothing happend", ekg::dock::fill | ekg::dock::next);
    p_label_status->set_text_align(ekg::dock::center);

    ekg::button("Inject", ekg::dock::next);
    auto p_textbox_process_id = ekg::textbox("process-id", "", ekg::dock::fill);
    ekg::pop_group();

    ekg::cpu::uievent ekg_ui_event {};

    while (mumuzinho::application.mainloop) {
        while (SDL_PollEvent(&mumuzinho::application.sdl_event)) {
            if (mumuzinho::application.sdl_event.type == SDL_QUIT) {
                mumuzinho::application.mainloop = false;
            }

            ekg::event(mumuzinho::application.sdl_event);
            if (ekg::listen(ekg_ui_event, mumuzinho::application.sdl_event)) {
                if (ekg_ui_event.tag == "Inject") {
                    check_handler(p_textbox_process_id->get_text(), p_label_status);
                }
            }
        }

        ekg::update();
        ekg::render();

        SDL_GL_SwapWindow(mumuzinho::application.p_sdl_root);
        SDL_Delay(16);
    }

    mumuzinho::application.win_api_controller.close_mu_handle();
    return 0;
}