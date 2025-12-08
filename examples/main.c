// test example

#include "lite_test.h"

int add(int a, int b) { return a + b; }

TEST(Math, Add) {
    EXPECT_EQ(3, add(1, 2));
    EXPECT_EQ(5, add(2, 2));
}

int main(int argc, char* argv[]) {
    return RUN_ALL_TESTS(argc, argv);
}
