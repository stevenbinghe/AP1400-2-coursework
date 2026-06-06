
#include <iostream>
#include <gtest/gtest.h>
#include "hw1.h"

int main(int argc, char **argv)
{
    if (false) // make false to run unit-tests
    {
        // debug section
        Matrix mat1 = algebra::random(5, 4, 1, 10);
        Matrix mat2 = algebra::random(4, 5, 1, 10);
        algebra::show(mat1);
        algebra::show(mat2);
        algebra::show(algebra::ero_sum(mat1, 0, 2, 1));
        Matrix mat = algebra::upper_triangular(mat1);
        algebra::show(mat);
    }
    else
    {
        ::testing::InitGoogleTest(&argc, argv);
        std::cout << "RUNNING TESTS ..." << std::endl;
        int ret{RUN_ALL_TESTS()};
        if (!ret)
            std::cout << "<<<SUCCESS>>>" << std::endl;
        else
            std::cout << "FAILED" << std::endl;
    }
    return 0;
}