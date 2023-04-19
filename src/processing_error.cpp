#include "processing_error.hpp"

namespace stardos {

ProcessingError::ProcessingError(std::string&& es) {
	this->error_string = es;
}

ProcessingError::ProcessingError(const std::string& es) {
	this->error_string = es;
}

const char* ProcessingError::what() const noexcept {
	return this->error_string.c_str();
}

}
