#include <exception>
#include <string>
namespace stardos {

class ProcessingError: std::exception {
private:
	std::string error_string;

public:
	ProcessingError(std::string&& es);
	ProcessingError(const std::string& es);

	virtual const char* what() const noexcept override;
};

}
