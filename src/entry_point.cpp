#include "platform/platform.hpp"

int32_t main(int32_t, char**) {
    mumuzinho::application.win_api_controller.check_and_solve_mu_state();

    mumuzinho::memory_input_info input_info {
        .p_description = "PTS remain",
        .address = 82374893274 // fake 
    };

    mumuzinho::memory_output_info output_info {};
    mumuzinho::application.win_api_controller.read_memory_output(&input_info, &output_info);

    output_info.p_value; // valor do pts

    mumuzinho::application.win_api_controller.close_mu_handle();

    return 0;
}