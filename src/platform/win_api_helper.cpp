#include "win_api_helper.hpp"

mumuzinho::process_state mumuzinho::win_api_controller::mu_process_state {};

void mumuzinho::window_api_controller::check_and_solve_mu_state() {
    mumuzinho::win_api_controller::mu_process_state = mumuzinho::process_state::not_found;
    
}