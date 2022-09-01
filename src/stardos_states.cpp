#include <cstdint>

#include "stardos_states.hpp"

namespace stardos {

bool is_error_state(int8_t state) {
        return state <= -1;
}

bool is_initialization_state(int8_t state) {
        return state >= 0 && state <= 9;
}

bool is_running_state(int8_t state) {
        return state == 10 or state == 11;
}

bool is_ready_state(int8_t state) {
        return state >= 12;
}

}
