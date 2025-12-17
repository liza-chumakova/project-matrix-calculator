#include <gtest/gtest.h>
#include "matrix.h"
#include "triangleMatrix.h"

// Тесты для Matrix
TEST(MatrixTest, can_create_by_default_constructor) {
    Matrix<int> mat;
    EXPECT_EQ(mat.getRows(), 0);
    EXPECT_EQ(mat.getCols(), 0);
}

TEST(MatrixTest, can_create_by_size_constructor) {
    Matrix<int> mat(3, 4);
    EXPECT_EQ(mat.getRows(), 3);
    EXPECT_EQ(mat.getCols(), 4);
}


TEST(MatrixTest, can_create_by_init_list) {
    Matrix<int> mat({{1, 1, 1}, 
                     {2, 2, 2}, 
                     {3, 3, 3}});

    EXPECT_EQ(mat.getRows(), 3);
    EXPECT_EQ(mat.getCols(), 3);

    EXPECT_EQ(mat.element(0, 0), 1);
    EXPECT_EQ(mat.element(0, 1), 1);
    EXPECT_EQ(mat.element(0, 2), 1);
    EXPECT_EQ(mat.element(1, 0), 2);
    EXPECT_EQ(mat.element(1, 1), 2);
    EXPECT_EQ(mat.element(1, 2), 2);
    EXPECT_EQ(mat.element(2, 0), 3);
    EXPECT_EQ(mat.element(2, 1), 3);
    EXPECT_EQ(mat.element(2, 2), 3);
}

TEST(MatrixTest, can_create_by_vector_of_vectors_constructor) {
    MathVector<MathVector<int>> mathVec = {
        {1, 1, 1},
        {2, 2, 2},
        {3, 3, 3}
    };

    Matrix<int> mat(mathVec);

    EXPECT_EQ(mat.getRows(), 3);
    EXPECT_EQ(mat.getCols(), 3);

    EXPECT_EQ(mat.element(0, 0), 1);
    EXPECT_EQ(mat.element(0, 1), 1);
    EXPECT_EQ(mat.element(0, 2), 1);
    EXPECT_EQ(mat.element(1, 0), 2);
    EXPECT_EQ(mat.element(1, 1), 2);
    EXPECT_EQ(mat.element(1, 2), 2);
    EXPECT_EQ(mat.element(2, 0), 3);
    EXPECT_EQ(mat.element(2, 1), 3);
    EXPECT_EQ(mat.element(2, 2), 3);
}

TEST(MatrixTest, is_add_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{2, 2, 2}, {4, 4, 4}, {6, 6, 6}});
    Matrix<int> matRes = mat1 + mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, check_operator_prisv) {
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    std::cout << "Testttt1" << std::endl;
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    std::cout << "Testttt2" << std::endl;
    Matrix<int> expected({{2, 2, 2}, {4, 4, 4}, {6, 6, 6}});
    std::cout << "Testttt3" << std::endl;
    Matrix<int> matRes(3, 3);
    std::cout << "Testttt4" << std::endl;
    matRes = mat1 + mat2;
    std::cout << "Testttt5" << std::endl;

    EXPECT_TRUE(matRes == expected);
    std::cout << "Testttt6" << std::endl;
}

TEST(MatrixTest, is_sub_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{0, 0, 0}, {0, 0, 0}, {0, 0, 0}});
    Matrix<int> matRes = mat1 - mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, is_mul_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> mat2({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    Matrix<int> expected({{6, 6, 6}, {12, 12, 12}, {18, 18, 18}});
    Matrix<int> matRes = mat1 * mat2;

    EXPECT_EQ(matRes, expected);
}

TEST(MatrixTest, is_scal_mul_correct)
{
    Matrix<int> mat1({{1, 1, 1}, {2, 2, 2}, {3, 3, 3}});
    int num = 3;
    Matrix<int> expected({{3, 3, 3}, {6, 6, 6}, {9, 9, 9}});
    Matrix<int> matRes = mat1 * num;

    EXPECT_EQ(matRes, expected);
}

// Тесты для TriangleMatrix
TEST(TriangleMatrixTest, can_create_by_default_constructor) {
    TriangleMatrix<int> triMat;
    EXPECT_EQ(triMat.getRows(), 0);
    EXPECT_EQ(triMat.getCols(), 0);
}

TEST(TriangleMatrixTest, can_create_by_size_constructor) {
    TriangleMatrix<int> triMat(3);
    EXPECT_EQ(triMat.getRows(), 3);
    EXPECT_EQ(triMat.getCols(), 3);
    EXPECT_EQ(triMat.element(0,0), 0);
    EXPECT_EQ(triMat.element(1, 1), 0);
    EXPECT_EQ(triMat.element(2, 2), 0);
}

TEST(TriangleMatrixTest, can_create_by_init_list_constructor) {
    Matrix<int> triMat({{1, 2, 3},{0, 4, 5},{0, 0, 6}});
    
    EXPECT_EQ(triMat.getRows(), 3);
    EXPECT_EQ(triMat.getCols(), 3);
    EXPECT_EQ(triMat.element(0, 0), 1);
    EXPECT_EQ(triMat.element(0, 1), 2);
    EXPECT_EQ(triMat.element(0, 2), 3);
    EXPECT_EQ(triMat.element(1, 1), 4);
    EXPECT_EQ(triMat.element(1, 2), 5);
    EXPECT_EQ(triMat.element(2, 2), 6);
}

TEST(TriangleMatrixTest, check_operator_prisv) {
    TriangleMatrix<int> triMat(2);
    triMat.element(0, 0) = 1;
    triMat.element(0, 1) = 2;
    triMat.element(1, 1) = 3;
    
    TriangleMatrix<int> triMat1;
    triMat1 = triMat;
    
    EXPECT_EQ(triMat1.getRows(), 2);
    EXPECT_EQ(triMat1.getCols(), 2);
    EXPECT_EQ(triMat1.element(0, 0), 1);
    EXPECT_EQ(triMat1.element(0, 1), 2);
    EXPECT_EQ(triMat1.element(1, 1), 3);
}


TEST(TriangleMatrixTest, is_add_correct) {
    TriangleMatrix<int> triMat(2);
    triMat.element(0, 0) = 1;
    triMat.element(0, 1) = 2;
    triMat.element(1, 1) = 3;
    
    TriangleMatrix<int> triMat1(2);
    triMat1.element(0, 0) = 4;
    triMat1.element(0, 1) = 5;
    triMat1.element(1, 1) = 6;
    
    TriangleMatrix<int> result = triMat + triMat1;
    
    EXPECT_EQ(result.element(0, 0), 5);
    EXPECT_EQ(result.element(0, 1), 7);
    EXPECT_EQ(result.element(1, 1), 9);
}

TEST(TriangleMatrixTest, is_sub_correct) {
    TriangleMatrix<int> triMat(2);
    triMat.element(0, 0) = 5;
    triMat.element(0, 1) = 7;
    triMat.element(1, 1) = 9;
    
    TriangleMatrix<int> triMat1(2);
    triMat1.element(0, 0) = 2;
    triMat1.element(0, 1) = 3;
    triMat1.element(1, 1) = 4;
    
    TriangleMatrix<int> result = triMat - triMat1;
    
    EXPECT_EQ(result.element(0, 0), 3);
    EXPECT_EQ(result.element(0, 1), 4);
    EXPECT_EQ(result.element(1, 1), 5);
}

TEST(TriangleMatrixTest, is_mul_correct) {
    TriangleMatrix<int> triMat(2);
    triMat.element(0, 0) = 1;
    triMat.element(0, 1) = 2;
    triMat.element(1, 1) = 4;
    
    TriangleMatrix<int> triMat1(2);
    triMat1.element(0, 0) = 2;
    triMat1.element(0, 1) = 0;
    triMat1.element(1, 1) = 3;
    
    TriangleMatrix<int> result = triMat * triMat1;
    
    EXPECT_EQ(result.element(0, 0), 2);
    EXPECT_EQ(result.element(0, 1), 6);
    EXPECT_EQ(result.element(1, 1), 12);
}

TEST(TriangleMatrixTest, is_scal_mul_correct) {
    TriangleMatrix<int> triMat(2);
    triMat.element(0, 0) = 1;
    triMat.element(0, 1) = 2;
    triMat.element(1, 1) = 3;
    
    TriangleMatrix<int> result = triMat * 3;
    
    EXPECT_EQ(result.element(0, 0), 3);
    EXPECT_EQ(result.element(0, 1), 6);
    EXPECT_EQ(result.element(1, 1), 9);
}

TEST(TriangleMatrixTest, size_exception) {
    TriangleMatrix<int> triMat(2);
    TriangleMatrix<int> triMat1(3);
    
    EXPECT_THROW(triMat + triMat1, std::logic_error);
    EXPECT_THROW(triMat - triMat1, std::logic_error);
    EXPECT_THROW(triMat * triMat1, std::logic_error);
}