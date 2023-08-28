#ifndef MUMUZINHO_PLATFORM_H
#define MUMUZINHO_PLATFORM_H

#include <iostream>
#include "win_api_helper.hpp"

namespace mumuzinho {
    struct runtime {
    public:
        mumuzinho::window_api_controller win_api_controller {};
    };

    extern mumuzinho::runtime application;
}

#endif