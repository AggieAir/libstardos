#include <cstdint>

namespace stardos {

const uint8_t RUNNING_STATE = 10;

bool is_error_state(int8_t state);
bool is_initialization_state(int8_t state);
bool is_running_state(int8_t state);
bool is_ready_state(int8_t state);

}
