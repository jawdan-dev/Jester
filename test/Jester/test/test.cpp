#include <Jester/jester.hpp>

JEST(ASSERT) {
	ASSERT(true);
	EXPECT_THROW(ASSERT(!true));
	EXPECT_THROW(ASSERT(false));
	ASSERT(!false);
}

JEST(EQUAL_NEQUAL) {
	EQUAL(0, 0);
	EXPECT_THROW(EQUAL(0, 1));
	NEQUAL(0, 1);
	EXPECT_THROW(NEQUAL(0, 0));
}

JEST(EXPECT_THROW) {
	EXPECT_THROW(throw std::runtime_error("Exception expected :)"));
}