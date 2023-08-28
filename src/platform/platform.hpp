#ifndef MUMUZINHO_PLATFORM_H
#define MUMUZINHO_PLATFORM_H

#include <iostream>
#include <ostream>
#include <sstream>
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
    };

    extern mumuzinho::runtime application;
}

#endif