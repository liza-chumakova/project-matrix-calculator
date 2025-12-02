#include "mathVector.h"

#include <gtest/gtest.h>

TEST(TestMVector, can_create_with_default_construct) {
    // Arrange & Act
    MathVector<int> vec;
    //ASSERT_NO_THROW(MathVector<int> vec);

    //Assert
    EXPECT_EQ(vec.size(), 0);
    EXPECT_EQ(vec.capacity(), 0);
    EXPECT_EQ(vec.data(), nullptr);
}

TEST(TestMVector, can_create_with_constructor_by_size) {
    // Arrange & Act
    MathVector<int> vec(18);

    //Assert
    EXPECT_EQ(vec.size(), 18);
    EXPECT_EQ(vec.capacity(), 30);
    EXPECT_NE(vec.data(), nullptr);
}

TEST(TestMVector, can_create_with_copying_constructor) {
    // Arrange & Act
    MathVector<int> vec({1, 2, 3, 4, 5});
    MathVector<int> vec1(vec);

    //Assert
    EXPECT_EQ(vec1.size(), 5);
    EXPECT_EQ(vec, vec1);
}

TEST(TestMVector, can_create_with_constructor_by_initializer_list) {
    // Arrange & Act
    MathVector<int> vec({1, 2, 3, 4, 5});
    //Assert
    EXPECT_EQ(vec.size(), 5);
    EXPECT_EQ(vec.capacity(), 15);
    EXPECT_NE(vec.data(), nullptr);

    for (int i = 0; i < vec.size(); ++i)
    {
        EXPECT_EQ(vec[i], i + 1);
    }
}

TEST(TestMVector, is_add_correct)
{
    MathVector<int> vec1({1, 2, 3, 4, 5});
    MathVector<int> vec2({1, 2, 3, 4, 5});
    MathVector<int> expected({2, 4, 6, 8, 10});
    MathVector<int> vecRes(5);
    vecRes = vec1 + vec2;

    EXPECT_EQ(vecRes, expected);
}

TEST(TestMVector, is_sub_correct)
{
    MathVector<int> vec1({2, 3, 4, 5, 6});
    MathVector<int> vec2({1, 2, 3, 4, 5});
    MathVector<int> expected({1, 1, 1, 1, 1});
    MathVector<int> vecRes(5);
    vecRes = vec1 - vec2;

    EXPECT_EQ(vecRes, expected);
}

TEST(TestMVectorv, is_mult_correct)
{
    MathVector<int> vec1({2, 3, 4});
    MathVector<int> vec2({1, 2, 3});
    int expected = 20;
    int Res;
    Res = vec1 * vec2;

    EXPECT_EQ(Res, expected);
}

TEST(TestVector, is_mult_on_scalar_correct)
{
    MathVector<int> vec1({2, 3, 4});
    MathVector<int> expected({6, 9, 12});
    int num = 3;
    MathVector<int> Res;
    Res = vec1 * num;

    EXPECT_EQ(Res, expected);
}

TEST(TestMVector, is_comparison_correct)
{
    MathVector<int> vec1({2, 3, 4});
    MathVector<int> vec2({2, 3, 4});
    bool expected = true;
    bool Res;
    Res = (vec1 == vec2);

    EXPECT_EQ(Res, expected);
}