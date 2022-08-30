import enum

class StateEnum(enum.IntEnum):
	RUNNING_STATE = 10
	READY_STATE_GENERIC = 11

def is_error_state(state: int) -> bool:
	return state <= -1

def is_initialization_state(state: int) -> bool:
	return 0 <= state <= 9

def is_running_state(state: int) -> bool:
	return state == 10

def is_ready_state(state: int) -> bool:
	return state >= 11
