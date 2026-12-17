#include <Jester/test/test.hpp>

#include <cstdlib>

const char* Jester::Exception::what() const noexcept {
	return m_msg.c_str();
}

Jester::TestInstance::TestInstance(const void(p_func()), const char* p_test_name) {
	try {
		p_func();
		return;
	} catch (const Exception& p_error) {
		fprintf(stderr, "\e[0;33m%s caught an error:\n\t\e[0;31m%s\e[0;0m\n", p_test_name, p_error.what());
	} catch (const std::exception& p_error) {
		fprintf(stderr, "\e[0;33m%s caught an unexpected error:\n\t\e[0;31m%s\e[0;0m\n", p_test_name, p_error.what());
	}
	exit(EXIT_FAILURE);
}

void Jester::test_assert(const std::string& p_line_prefix, bool p_condition, const std::string& p_condition_string) {
	if (p_condition)
		return;
	throw Exception("{0}: \"{1}\" evaluated to false.", p_line_prefix, p_condition_string);
}
void Jester::test_expect_throw(const std::string& p_line_prefix, std::function<void()> p_expression, const std::string& p_expression_string) {
	try {
		p_expression();
	} catch (std::exception exception) {
		return;
	}
	throw Exception("{0}: expression \"{1}\" failed to throw.", p_line_prefix, p_expression_string);
}
