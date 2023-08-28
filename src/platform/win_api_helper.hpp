#ifndef MUMUZINHO_PLATFORM_WIN_API_HELPER_H
#define MUMUZINHO_PLATFORM_WIN_API_HELPER_H

#include <window.h>

namespace mumuzinho {
    enum class process_state {
        found, not_found, unable_to_access
    };

    struct win_api_controller {
    public:
        static mumuzinho::process_state mu_process_state {};
    public:
        HINSTANCE hinstance {};
        HANDLE mu_handle {};
    public:
        void check_and_solve_mu_state();
    };
}

#endif