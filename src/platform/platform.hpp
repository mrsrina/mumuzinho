#ifndef MUMUZINHO_PLATFORM_H
#define MUMUZINHO_PLATFORM_H

#include <iostream>
#include <ostream>
#include <sstream>

#include <SDL2/SDL.h>
#include <GL/GLEW.h>
#include "win_api_helper.hpp"

namespace mumuzinho {
    struct log {
    protected:
        std::ostringstream ostring_stream {};
    public:
        log() {
            this->ostring_stream << "[🐄-MUMUZINHO] ";
        }

        ~log() {
            std::cout << this->ostring_stream.str() << std::endl;
        }
    public:
        template<typename t>
        mumuzinho::log &operator<<(t log) {
            this->ostring_stream << log;
            return *this;
        }
    };

    struct runtime {
    public:
        mumuzinho::win_api_controller win_api_controller {};
        const char *p_process_name {};
        uint64_t process_id {};
    public:
        SDL_Window *p_sdl_root {};
        SDL_Event sdl_event {};
        bool mainloop {true};
    };

    extern mumuzinho::runtime application;
}

#endif