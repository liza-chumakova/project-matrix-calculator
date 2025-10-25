#include <gtest/gtest.h>
#include "matrix.h"
#include "triangleMatrix.h"

// Тесты для Matrix
TEST(MatrixTest, can_create_by_default_constructor) {
    Matrix<double> mat;
    EXPECT_EQ(mat.getRows(), 0);
    EXPECT_EQ(mat.getCols(), 0);
}

TEST(MatrixTest, can_create_by_size_constructor) {
    Matrix<double> mat(3, 4);
    EXPECT_EQ(mat.getRows(), 3);
    EXPECT_EQ(mat.getCols(), 4);
}


TEST(MatrixTest, can_create_by_init_list) {
    Matrix<int> mat({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});

    EXPECT_EQ(mat.getRows(), 3);
    EXPECT_EQ(mat.getCols(), 3);
}

TEST(MatrixTest, is_add_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{2, 2, 2}, {4, 4, 4}, {6, 6, 6}});
    const Matrix<int> &matRes = mat1 + mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, check_copy_construct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{2, 2, 2}, {4, 4, 4}, {6, 6, 6}});
    const Matrix<int> matRes = mat1 + mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, check_assignment) {
    // Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    // Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    // Matrix<int> expected({{2, 2, 2}, {4, 4, 4}, {6, 6, 6}});
    // Matrix<int> matRes(3, 3);
    // matRes = mat1 + mat2;

    // EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, is_sub_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{0, 0, 0}, {0, 0, 0}, {0, 0, 0}});
    const Matrix<int> &matRes = mat1 - mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, is_mul_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{6, 6, 6}, {12, 12, 12}, {18, 18, 18}});
    const Matrix<int> &matRes = mat1 * mat2;

    EXPECT_EQ(matRes, expected);
}

// TEST(MatrixTest, is_scal_mul_correct)
// {
//     Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
//     int num = 3;
//     Matrix<int> expected({{3, 3, 3}, {6, 6, 6}, {9, 9, 9}});
//     const Matrix<int> &matRes = mat1 * num;

//     EXPECT_EQ(matRes, expected);
// }

// Тесты для TriangleMatrix
TEST(TriangleMatrixTest, can_create_by_default_constructor) {
    TriangleMatrix<double> triMat(4);
    EXPECT_EQ(triMat.getRows(), 4);
    EXPECT_EQ(triMat.getCols(), 4);
}
