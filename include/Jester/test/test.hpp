#pragma once

#include <string>
#include <functional>
#include <exception>
#include <format>

#define __STRINGIFY(x) #x
#define STRINGIFY(x)   __STRINGIFY(x)
#define LINE_PREFIX	   __FILE_NAME__ ":" STRINGIFY(__LINE__)

namespace Jester
{
class Exception : public std::exception {
public:
	template<typename... Args>
	Exception(const std::format_string<Args...> p_format, Args&&... p_args);

	virtual const char* what() const noexcept override;

private:
	std::string m_msg;
};

class TestInstance {
public:
	TestInstance(const void(p_func()), const char* p_test_name);
};

void test_assert(const char* p_line_prefix, bool p_condition, const char* p_condition_string);
template<typename T>
void test_equal(const char* p_line_prefix, const T& p_a, const char* p_a_string, const T& p_b, const char* p_b_string);
template<typename T>
void test_nequal(const char* p_line_prefix, const T& p_a, const char* p_a_string, const T& p_b, const char* p_b_string);
void test_expect_throw(const char* p_line_prefix, std::function<void()> p_expression, const char* p_expression_string);
}

#define JEST(p_test_name)                                                                                           \
	static const void jester_test_func_##p_test_name();                                                             \
	static Jester::TestInstance jester_test_##p_test_name(&jester_test_func_##p_test_name, STRINGIFY(p_test_name)); \
	static const void jester_test_func_##p_test_name()

#define ASSERT(p_condition) \
	Jester::test_assert(LINE_PREFIX, p_condition, #p_condition);
#define EQUAL(p_a, p_b) \
	Jester::test_equal(LINE_PREFIX, p_a, STRINGIFY(p_a), p_b, #p_b);
#define NEQUAL(p_a, p_b) \
	Jester::test_nequal(LINE_PREFIX, p_a, STRINGIFY(p_a), p_b, #p_b);
#define EXPECT_THROW(p_expression) \
	Jester::test_expect_throw(LINE_PREFIX, [&]() { p_expression; }, #p_expression);

#include "test.ipp"