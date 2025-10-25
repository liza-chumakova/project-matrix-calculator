#include "vector.h"

#include <gtest/gtest.h>

TEST(TestVector, can_create_with_default_construct) {
    // Arrange & Act
    TVector<int> vec;
    //ASSERT_NO_THROW(TVector<int> vec);

    //Assert
    EXPECT_EQ(vec.size(), 0);
    EXPECT_EQ(vec.capacity(), 0);
    EXPECT_EQ(vec.data(), nullptr);
}

TEST(TestVector, can_create_with_constructor_by_size) {
    // Arrange & Act
    TVector<int> vec(18);

    //Assert
    EXPECT_EQ(vec.size(), 18);
    EXPECT_EQ(vec.capacity(), 30);
    EXPECT_NE(vec.data(), nullptr);
}

TEST(TestVector, can_create_with_copying_constructor) {
    // Arrange & Act
    TVector<int> vec({1, 2, 3, 4, 5});
    TVector<int> vec1(vec);

    //Assert
    EXPECT_EQ(vec1.size(), 5);
    EXPECT_EQ(vec, vec1);
}

TEST(TestVector, can_create_with_constructor_by_initializer_list) {
    // Arrange & Act
    TVector<int> vec({1, 2, 3, 4, 5});
    //Assert
    EXPECT_EQ(vec.size(), 5);
    EXPECT_EQ(vec.capacity(), 15);
    EXPECT_NE(vec.data(), nullptr);

    for (int i = 0; i < vec.size(); ++i)
    {
        EXPECT_EQ(vec[i], i + 1);
    }
}

TEST(TestVector, is_returning_first_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});

    EXPECT_EQ(vec.front(), 1);
}

TEST(TestVector, is_returning_last_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});

    EXPECT_EQ(vec.back(), 5);
}

TEST(TestVector, is_pop_front_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});
    vec.pop_front();
    TVector<int> expected({2, 3, 4, 5});

    EXPECT_EQ(vec, expected);
}

TEST(TestVector, is_pop_back_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});
    vec.pop_back();
    TVector<int> expected({1, 2, 3, 4});

    EXPECT_EQ(vec, expected);
}


TEST(TestVector, is_push_front_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});
    vec.push_front(0);
    TVector<int> expected({0, 1, 2, 3, 4, 5});

    EXPECT_EQ(vec, expected);
}

TEST(TestVector, is_push_back_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});
    vec.push_back(6);
    TVector<int> expected({1, 2, 3, 4, 5, 6});

    EXPECT_EQ(vec, expected);
}

TEST(TestVector, is_insert_correct)
{
    TVector<int> vec({1, 2, 3, 4, 5});
    vec.insert(3, 300);
    TVector<int> expected({1, 2, 300, 3, 4, 5});

    EXPECT_EQ(vec.size(), expected.size());
    EXPECT_TRUE(vec == expected);
}
