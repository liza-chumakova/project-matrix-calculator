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

TEST(TestVectorIt, can_read) {
    TVector<int> vec(0);

    for (int i = 0; i < 10; ++i) {
        vec.push_back(i + 1);
    }

    int expected_val = 1;

    for (TVector<int>::Iterator it = vec.begin(); it != vec.end(); ++it) {
        EXPECT_EQ(*it, expected_val);
        expected_val++;
    }
}

TEST(TestVectorIt, can_write) {
    TVector<int> vec(0);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(6);
    vec.push_back(9);
    vec.push_back(0);
    EXPECT_EQ(vec.size(), 5);

    int expected_val = 1;
    for (TVector<int>::Iterator it = vec.begin(); it != vec.end(); it++) {
        *it = expected_val++;
    }
    EXPECT_EQ(vec.size(), 5);

    expected_val = 1;

    for (TVector<int>::Iterator it = vec.begin(); it != vec.end(); it++) {
        EXPECT_EQ(*it, expected_val);
        ++expected_val;
    }
    EXPECT_EQ(vec.size(), 5);
}

TEST(TestVectorIt, is_empty_correct) {
    TVector<int> vec(0);

    int number_of_iterations = 0;

    EXPECT_NO_THROW (
        for (TVector<int>::Iterator it = vec.begin(); it != vec.end(); it++) {
            *it = 0;
            ++number_of_iterations;
        }
    );
    EXPECT_EQ(number_of_iterations, 0);
}

TEST(TestVectorIt, is_reiterator_correct) {
    TVector<int> vec{1, 2, 3, 4, 5};
    
    TVector<int>::Iterator it = vec.begin();
    ++it;
    EXPECT_EQ(*it, 2);
    
    --it;
    EXPECT_EQ(*it, 1);
    
    ++it; ++it;
    EXPECT_EQ(*it, 3);
    
    --it;
    EXPECT_EQ(*it, 2);
}

//добавить проверку реверсивного итератора
