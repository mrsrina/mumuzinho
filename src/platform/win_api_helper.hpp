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
        uint32_t address {};
        uint64_t size {};
    };

    struct memory_output_info {
    public:
        const char *p_description {};
        void *p_value {};
    };

    struct win_api_controller {
    public:
        static mumuzinho::process_state mu_process_state;
    public:
        HINSTANCE hinstance {};
        HANDLE mu_handle {};
    public:
        mumuzinho::result read_memory_output(const mumuzinho::memory_input_info *p_memory_input_info, mumuzinho::memory_output_info *p_memory_output_info);

        void check_and_solve_mu_state();
        void close_mu_handle();
    };
}

#endif