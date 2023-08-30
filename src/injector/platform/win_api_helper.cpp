#include "win_api_helper.hpp"
#include "platform.hpp"

mumuzinho::process_state mumuzinho::win_api_controller::mu_process_state {};

mumuzinho::result mumuzinho::win_api_controller::read_memory(mumuzinho::memory_input_info &memory_input_info,
                                                             void *p_output) {

    if (ReadProcessMemory(this->mu_handle,
                (LPCVOID) memory_input_info.address,
                          p_output,
                          memory_input_info.size, NULL)) {
        return mumuzinho::result::success;
    }

    mumuzinho::log() << "Failed to access memory '" << memory_input_info.p_description << "'!";
    return mumuzinho::result::failed;
}

mumuzinho::result mumuzinho::win_api_controller::write_memory(mumuzinho::memory_input_info &memory_input_info,
                                                              void *p_fill) {

    if (WriteProcessMemory(this->mu_handle,
                 (LPVOID)  memory_input_info.address,
                 (LPCVOID) p_fill,
                           memory_input_info.size, NULL)) {
        return mumuzinho::result::success;
    }

    mumuzinho::log() << "Failed to access memory '" << memory_input_info.p_description << "'!";
    return mumuzinho::result::failed;
}

void mumuzinho::win_api_controller::check_and_solve_mu_state() {
    this->mu_handle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, mumuzinho::application.process_id);
    if (this->mu_handle == NULL) {
        mumuzinho::log() << "Unable to find process (try run as adminstrator or check the ID typed)!";
        mumuzinho::win_api_controller::mu_process_state = mumuzinho::process_state::not_found;
        return;
    }

    mumuzinho::log() << "Process found!";
    mumuzinho::win_api_controller::mu_process_state = mumuzinho::process_state::found;
    // 00105B70
}

void mumuzinho::win_api_controller::close_mu_handle() {
    mumuzinho::log() << "Handle closed!";
    CloseHandle(this->mu_handle);
}