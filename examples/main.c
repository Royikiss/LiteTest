#include "lite_test.h"
#include <string.h>

// ==========================================
// Helper Functions for Testing
// ==========================================

int add(int a, int b) { 
    return a + b; 
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

const char* get_greeting(void) {
    return "Hello, World!";
}

int is_even(int n) {
    return (n % 2) == 0;
}

// ==========================================
// Test Suite 1: Basic Integer Comparisons
// ==========================================

TEST(IntegerTests, EqualityPass) {
    EXPECT_EQ(5, 5);
    EXPECT_EQ(0, 0);
    EXPECT_EQ(-10, -10);
    EXPECT_EQ(add(2, 3), 5);
    EXPECT_EQ(100, add(50, 50));
}

TEST(IntegerTests, InequalityPass) {
    EXPECT_NE(5, 6);
    EXPECT_NE(0, 1);
    EXPECT_NE(-5, 5);
    EXPECT_NE(add(1, 1), 3);
}

TEST(IntegerTests, GreaterThanPass) {
    EXPECT_GT(10, 5);
    EXPECT_GT(1, 0);
    EXPECT_GT(0, -1);
    EXPECT_GT(add(5, 5), 9);
}

TEST(IntegerTests, LessThanPass) {
    EXPECT_LT(5, 10);
    EXPECT_LT(0, 1);
    EXPECT_LT(-1, 0);
    EXPECT_LT(subtract(10, 5), 10);
}

TEST(IntegerTests, GreaterOrEqualPass) {
    EXPECT_GE(10, 10);
    EXPECT_GE(10, 5);
    EXPECT_GE(0, 0);
    EXPECT_GE(add(3, 3), 6);
}

TEST(IntegerTests, LessOrEqualPass) {
    EXPECT_LE(10, 10);
    EXPECT_LE(5, 10);
    EXPECT_LE(0, 0);
    EXPECT_LE(subtract(10, 5), 10);
}

// ==========================================
// Test Suite 2: String Comparisons
// ==========================================

TEST(StringTests, StringEqualityPass) {
    EXPECT_EQ("hello", "hello");
    EXPECT_EQ("", "");
    EXPECT_EQ(get_greeting(), "Hello, World!");
    
    const char* str1 = "test";
    const char* str2 = "test";
    EXPECT_STREQ(str1, str2);
}

TEST(StringTests, StringInequalityPass) {
    EXPECT_NE("hello", "world");
    EXPECT_NE("abc", "def");
    EXPECT_STRNE("Hello", "hello");
    EXPECT_STRNE("test", "TEST");
}

TEST(StringTests, EmptyAndNullStrings) {
    EXPECT_EQ("", "");
    const char* empty1 = "";
    const char* empty2 = "";
    EXPECT_STREQ(empty1, empty2);
}

// ==========================================
// Test Suite 3: Boolean Assertions
// ==========================================

TEST(BooleanTests, TrueAssertions) {
    EXPECT_TRUE(1);
    EXPECT_TRUE(5 > 3);
    EXPECT_TRUE(is_even(4));
    EXPECT_TRUE(add(2, 2) == 4);
}

TEST(BooleanTests, FalseAssertions) {
    EXPECT_FALSE(0);
    EXPECT_FALSE(5 < 3);
    EXPECT_FALSE(is_even(3));
    EXPECT_FALSE(add(2, 2) == 5);
}

// ==========================================
// Test Suite 4: Floating Point Tests
// ==========================================

TEST(FloatTests, FloatEquality) {
    EXPECT_EQ(3.14, 3.14);
    EXPECT_EQ(0.0, 0.0);
    EXPECT_EQ(divide(10.0, 2.0), 5.0);
}

TEST(FloatTests, FloatComparisons) {
    EXPECT_GT(3.14, 2.0);
    EXPECT_LT(2.0, 3.14);
    EXPECT_GE(3.14, 3.14);
    EXPECT_LE(2.0, 2.0);
}

TEST(FloatTests, NegativeFloats) {
    EXPECT_EQ(-3.14, -3.14);
    EXPECT_GT(-1.0, -2.0);
    EXPECT_LT(-2.0, -1.0);
}

// ==========================================
// Test Suite 5: Edge Cases
// ==========================================

TEST(EdgeCases, ZeroValues) {
    EXPECT_EQ(0, 0);
    EXPECT_NE(0, 1);
    EXPECT_GT(1, 0);
    EXPECT_LT(0, 1);
    EXPECT_GE(0, 0);
    EXPECT_LE(0, 0);
}

TEST(EdgeCases, NegativeNumbers) {
    EXPECT_EQ(-5, -5);
    EXPECT_NE(-5, 5);
    EXPECT_GT(-1, -10);
    EXPECT_LT(-10, -1);
}

TEST(EdgeCases, LargeNumbers) {
    EXPECT_EQ(1000000, 1000000);
    EXPECT_GT(1000000, 999999);
    EXPECT_LT(999999, 1000000);
}

TEST(EdgeCases, MixedOperations) {
    EXPECT_EQ(add(10, 20), 30);
    EXPECT_EQ(subtract(20, 10), 10);
    EXPECT_EQ(multiply(5, 6), 30);
    EXPECT_GT(multiply(3, 4), 10);
}

// ==========================================
// Test Suite 6: Intentional Failures (for demo)
// ==========================================

TEST(FailureDemo, IntegerFailures) {
    EXPECT_EQ(1, 1);  // Pass
    EXPECT_EQ(10, 20); // Fail - shows mismatch
    EXPECT_GT(5, 10);  // Fail - 5 is not > 10
}

TEST(FailureDemo, StringFailures) {
    EXPECT_EQ("hello", "hello"); // Pass
    EXPECT_EQ("abc", "def");     // Fail - different strings
    EXPECT_STREQ("Hello", "hello"); // Fail - case sensitive
}

TEST(FailureDemo, MixedFailures) {
    EXPECT_TRUE(1);        // Pass
    EXPECT_FALSE(1);       // Fail - 1 is true
    EXPECT_NE(5, 5);       // Fail - they are equal
    EXPECT_LT(10, 5);      // Fail - 10 is not < 5
}

// ==========================================
// Test Suite 7: Complex Scenarios
// ==========================================

TEST(ComplexTests, ChainedOperations) {
    int result = add(add(1, 2), add(3, 4));
    EXPECT_EQ(result, 10);
    
    int nested = multiply(add(2, 3), subtract(10, 8));
    EXPECT_EQ(nested, 10);
}

TEST(ComplexTests, MultipleAssertions) {
    int x = 5;
    EXPECT_GT(x, 0);
    EXPECT_LT(x, 10);
    EXPECT_GE(x, 5);
    EXPECT_LE(x, 5);
    EXPECT_NE(x, 0);
    EXPECT_EQ(x, 5);
}

TEST(ComplexTests, StringManipulation) {
    const char* greeting = get_greeting();
    EXPECT_STREQ(greeting, "Hello, World!");
    EXPECT_STRNE(greeting, "Goodbye!");
    EXPECT_TRUE(strlen(greeting) > 0);
}

TEST(ALL, Worng) {
    EXPECT_EQ(1, 2);
    EXPECT_STREQ("foo", "bar");
    EXPECT_TRUE(0);
    EXPECT_FALSE(1);
}

// ==========================================
// ASSERT 系列测试 - 失败后立即终止
// ==========================================

TEST(AssertTests, AssertSuccess) {
    int* ptr = (int*)0x1234;  // 非空指针
    ASSERT_NOT_NULL(ptr);     // 通过，继续执行
    ASSERT_EQ(5, 5);          // 通过
    ASSERT_TRUE(1);           // 通过
    ASSERT_FALSE(0);          // 通过
    EXPECT_EQ(1, 1);          // 这行会执行
}

TEST(AssertTests, AssertFailEarly) {
    EXPECT_EQ(1, 1);          // 通过 (1 assertion)
    ASSERT_EQ(1, 2);          // 失败！立即终止 (1 assertion)
    EXPECT_EQ(3, 3);          // 这行不会执行
    EXPECT_EQ(4, 4);          // 这行也不会执行
}

TEST(AssertTests, NullPointerGuard) {
    int* ptr = NULL;
    ASSERT_NOT_NULL(ptr);     // 失败！立即终止
    // 下面的代码不会执行，避免了空指针解引用
    EXPECT_EQ(*ptr, 42);
}

// 对比：EXPECT 失败后继续执行
TEST(AssertTests, ExpectContinues) {
    EXPECT_EQ(1, 2);          // 失败，但继续
    EXPECT_EQ(2, 3);          // 失败，但继续
    EXPECT_EQ(3, 3);          // 通过
    // 总共 3 个断言，2 个失败
}

int main(void) {
    return RUN_ALL_TESTS();
}