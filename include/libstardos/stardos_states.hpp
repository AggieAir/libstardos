#include <cstdint>

namespace stardos {

enum NodeState : int8_t {
	PRIMARY_OPERATION = 10,
	SECONDARY_OPERATION = 11,
	READY_STATE_GENERIC = 12,
};

bool is_error_state(int8_t state);
bool is_initialization_state(int8_t state);
bool is_running_state(int8_t state);
bool is_ready_state(int8_t state);

}
