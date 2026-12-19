#include "test.hpp"

namespace Jester
{
template<typename... Args>
Exception::Exception(const std::format_string<Args...> p_format, Args&&... p_args) :
	m_msg(std::format(p_format, p_args...)) {}

template<typename T, typename V>
void test_equal(const std::string& p_line_prefix, const T& p_a, const std::string& p_a_string, const V& p_b, const std::string& p_b_string) {
	if ((p_a == p_b) && !(p_a != p_b))
		return;
	throw Exception("{0}: \"{1}\" and \"{2}\" are unexpectedly not equal.", p_line_prefix, p_a_string, p_b_string);
}
template<typename T, typename V>
void test_nequal(const std::string& p_line_prefix, const T& p_a, const std::string& p_a_string, const V& p_b, const std::string& p_b_string) {
	if (!(p_a == p_b) && (p_a != p_b))
		return;
	throw Exception("{0}: \"{1}\" and \"{2}\" are unexpectedly equal.", p_line_prefix, p_a_string, p_b_string);
}
}
