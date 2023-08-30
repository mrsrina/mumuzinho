#ifndef MUMUZINHO_PLATFORM_WIN_API_HELPER_H
#define MUMUZINHO_PLATFORM_WIN_API_HELPER_H

#include <windows.h>
#include <cstdint>

namespace mumuzinho {
    enum class process_state {
        found, not_found, unable_to_access
    };

    enum class result {
        success, failed
    };

    struct memory_input_info {
    public:
        const char *p_description {};
        uint64_t address {};
        uint64_t size {};
    };

    struct win_api_controller {
    public:
        static mumuzinho::process_state mu_process_state;
    public:
        HINSTANCE hinstance {};
        HANDLE mu_handle {};
    public:
        mumuzinho::result read_memory(mumuzinho::memory_input_info &memory_input_info, void *p_output);
        mumuzinho::result write_memory(mumuzinho::memory_input_info &memory_input_info, void *p_fill);

        void check_and_solve_mu_state();
        void close_mu_handle();
    };
}

#endif