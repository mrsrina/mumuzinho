#include "win_api_helper.hpp"
#include "platform.hpp"

mumuzinho::process_state mumuzinho::win_api_controller::mu_process_state {};

mumuzinho::result mumuzinho::win_api_controller::read_memory_output(const mumuzinho::memory_input_info *p_memory_input_info,
                                     mumuzinho::memory_output_info *p_memory_output_info) {

    p_memory_output_info->p_description = p_memory_input_info->p_description;

    if (ReadProcessMemory(this->mu_handle,
                          &p_memory_input_info->address,
                          &p_memory_output_info->p_value,
                          p_memory_input_info->size, NULL)) {
        mumuzinho::result::success;   
    }

    return mumuzinho::result::failed;
}

void mumuzinho::win_api_controller::check_and_solve_mu_state() {
    this->mu_handle = OpenProcess(PROCESS_VM_READ, FALSE, 4192);
    if (this->mu_handle == NULL) {
        mumuzinho::log() << "Unable to find MU process, try run as adminstrator!";
        mumuzinho::win_api_controller::mu_process_state = mumuzinho::process_state::not_found;
        return;
    }

    mumuzinho::log() << "MU process found!";
    mumuzinho::win_api_controller::mu_process_state = mumuzinho::process_state::found;
}

void mumuzinho::win_api_controller::close_mu_handle() {
    mumuzinho::log() << "MU handle closed!";
    CloseHandle(this->mu_handle);
}