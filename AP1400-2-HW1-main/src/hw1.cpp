#include "hw1.h"



static inline void CheckSize(size_t n, size_t m)
{
	if (n == 0 || m == 0)
	{
		throw std::logic_error("size must be non-zero");
	}
}
static inline void CheckEmpty(const Matrix& matrix)
{
	if (matrix.size() == 0)
	{
		throw std::logic_error("matrix is empty");
	}
	if (matrix[0].size() == 0)
	{
		throw std::logic_error("matrix is empty");
	}
}
static inline void CheckMul(const Matrix& matrix1, const Matrix& matrix2)
{
	if (matrix1[0].size() != matrix2.size())
	{
		throw std::logic_error("matrix1's m shloud equal to matrix2's n");
	}
}
static inline void CheckSizeEqual(const Matrix& matrix1, const Matrix& matrix2)
{
	CheckEmpty(matrix1);
	CheckEmpty(matrix2);
	if (matrix1.size() != matrix2.size() || matrix1[0].size() != matrix2[0].size())
	{
		throw std::logic_error("the size of matrix1 should equal to the size of matrix2");
	}
}
static inline void CheckSquare(const Matrix& matrix)
{
	if (matrix.size() != matrix[0].size())
	{
		throw std::logic_error("determinant should be square");
	}
}


namespace algebra {
	Matrix zeros(size_t n, size_t m)
	{
		CheckSize(n, m);
		return Matrix(n, std::vector<double>(m, 0));
	}
	Matrix ones(size_t n, size_t m)
	{
		CheckSize(n, m);
		return Matrix(n, std::vector<double>(m, 1));
	}
	Matrix random(size_t n, size_t m, double min, double max)
	{
		CheckSize(n, m);
		if (min >= max)
		{
			throw std::logic_error("min should smaller than max");
		}
		Matrix mat = zeros(n, m);
		std::random_device rd;
		std::default_random_engine e(rd());
		std::uniform_real_distribution<> u(min, max);
		for (auto& v : mat)
		{
			for (double& elem : v)
			{
				elem = u(e);
			}
		}
		return mat;
	}
	void show(const Matrix& matrix)
	{
		std::cout << std::fixed << std::setprecision(3);
		for (auto v : matrix)
		{
			for (double elem : v)
			{
				std::cout << elem << "\t";
			}
			std::cout << std::endl;
		}
		std::cout << std::defaultfloat << std::setprecision(6); 
	}
	Matrix multiply(const Matrix& matrix, double c)
	{
		CheckEmpty(matrix);
		Matrix mat = matrix;
		for (auto& v : mat)
		{
			for (double& e : v)
			{
				e = e * c;
			}
		}
		return mat;
	}
	Matrix multiply(const Matrix& matrix1, const Matrix& matrix2)
	{
		if (matrix1.empty() && matrix2.empty())
			return {};
		CheckEmpty(matrix1);
		CheckEmpty(matrix2);
		CheckMul(matrix1, matrix2);
		Matrix mat = zeros(matrix1.size(), matrix2[0].size());
		int len = matrix2.size();
		int n = 0, m = 0;
		for (auto& v : mat)
		{
			
			for (double& elem : v)
			{
				for (int count = 0; count < len; count++)
				{
					elem += matrix1[n][count] * matrix2[count][m];
				}
				m += 1;
			}
			n += 1;
			m = 0;
		}
		return mat;
	}
	Matrix sum(const Matrix& matrix, double c)
	{
		if (matrix.empty())
			return {};
		CheckEmpty(matrix);
		Matrix result_mat = matrix;
		for (auto& v : result_mat)
		{
			for (double& elem : v)
			{
				elem += c;
			}
		}
		return result_mat;
	}
	Matrix sum(const Matrix& matrix1, const Matrix& matrix2)
	{
		if (matrix1.empty() && matrix2.empty())
			return {};
		CheckSizeEqual(matrix1, matrix2);
		Matrix result_mat = matrix1;
		for (int i = 0; i < matrix1.size(); i++)
		{
			for (int j = 0; j < matrix1[0].size(); j++)
			{
				result_mat[i][j] = matrix1[i][j] + matrix2[i][j];
			}
		}
		return result_mat;
	}
	Matrix transpose(const Matrix& matrix)
	{
		if (matrix.empty())
			return {};
		CheckEmpty(matrix);
		int n = matrix.size();
		int m = matrix[0].size();
		Matrix result_matrix = zeros(m, n);
		for (int i = 0; i < m; i++)
		{
			for (int j = 0; j < n; j++)
			{
				result_matrix[i][j] = matrix[j][i];
			}
		}
		return result_matrix;
	}
	Matrix minor(const Matrix& matrix, size_t n, size_t m)
	{
		CheckEmpty(matrix);
		if (n >= matrix.size() || m >= matrix[0].size())
			throw std::logic_error("n or m exceed the size of matrix");
		Matrix mat = matrix;
		mat.erase(mat.begin() + n);
		for (auto& v : mat)
		{
			v.erase(v.begin() + m);
		}
		return mat;
	}
	double determinant(const Matrix& matrix)
	{
		if (matrix.empty())
			return 1;
		CheckEmpty(matrix);
		CheckSquare(matrix);
		int size = matrix.size();
		if (size == 1)
			return matrix[0][0];
		else if (size == 2)
			return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
		else
		{
			double result = 0;
			int pt = 1;
			for (int i = 0; i < size; i++)
			{
				result += pt * matrix[0][i] * determinant(minor(matrix, 0, i));
				pt = -pt;
			}
			return result;
		}
	}
	static inline void CheckSpecial(const Matrix& matrix)
	{
		if (determinant(matrix) == 0)
		{
			throw std::logic_error("matrix should not be special");
		}
	}
	static inline int getn(const Matrix& matrix)
	{
		return matrix.size();
	}
	static inline int getm(const Matrix& matrix)
	{
		return matrix[0].size();
	}
	Matrix inverse(const Matrix& matrix)
	{
		if (matrix.empty())
			return {};
		CheckEmpty(matrix);
		CheckSquare(matrix);
		double result = determinant(matrix);
		if (result == 0)
		{
			throw std::logic_error("matrix should not be special");
		}
		Matrix mat = zeros(getn(matrix), getm(matrix));
		for (int i = 0; i < getn(matrix); i++)
		{
			for (int j = 0; j < getm(matrix); j++)
			{
				mat[i][j] = determinant(minor(matrix, i, j)) * ((i + j) % 2 == 0 ? 1 : -1);
			}
		}
		mat = transpose(mat);
		mat = multiply(mat, 1 / result);
		return mat;
	}
	Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2, int axis)
	{
		CheckEmpty(matrix1);
		CheckEmpty(matrix2);
		if (axis == 0)
		{
			if (getm(matrix1) != getm(matrix2))
			{
				throw std::logic_error("m should be equal");
			}
			Matrix mat;
			mat.reserve(getn(matrix1) + getn(matrix2));
			for (auto& v : matrix1)
			{
				mat.emplace_back(v);
			}
			for (auto& v : matrix2)
			{
				mat.emplace_back(v);
			}
			return mat;
		}
		else if (axis == 1)
		{
			size_t n1 = getn(matrix1), n2 = getn(matrix2), m1 = getm(matrix1), m2 = getm(matrix2);
			if (n1 != n2)
			{
				throw std::logic_error("n should be equal");
			}
			Matrix mat;
			mat.reserve(n1);
			for (int i = 0; i < n1; i++)
			{
				std::vector<double> row;
				row.reserve(m1 + m2);
				for (double elem : matrix1[i])
				{
					row.emplace_back(elem);
				}
				for (double elem : matrix2[i])
				{
					row.emplace_back(elem);
				}
				mat.emplace_back(row);
			}
			return mat;
		}
		else
			throw std::logic_error("axis should be 0 or 1");
	}
	Matrix ero_swap(const Matrix& matrix, size_t r1, size_t r2)
	{
		CheckEmpty(matrix);
		if (r1 >= getn(matrix) || r2 >= getn(matrix))
			throw std::logic_error("r1,r2 exceeded");
		Matrix mat = matrix;
		mat[r1].swap(mat[r2]);
		return mat;
	}
	Matrix ero_multiply(const Matrix& matrix, size_t r, double c)
	{
		CheckEmpty(matrix);
		if (r >= getn(matrix))
			throw std::logic_error("r exceeded");
		Matrix mat = matrix;
		for (double& elem : mat[r])
		{
			elem *= c;
		}
		return mat;
	}
	Matrix ero_sum(const Matrix& matrix, size_t r1, double c, size_t r2)//r1*c add to r2
	{
		CheckEmpty(matrix);
		if (r1 >= getn(matrix) || r2 >= getn(matrix))
			throw std::logic_error("r1,r2 exceeded");
		Matrix mat = matrix;
		for (int i = 0; i < getm(mat); i++)
		{
			mat[r2][i] += mat[r1][i] * c;
		}
		return mat;
	}
	Matrix upper_triangular(const Matrix& matrix)
	{
		if (matrix.empty())
			return {};
		CheckEmpty(matrix);
		CheckSquare(matrix);
		Matrix mat = matrix;
		for (int j = 0; j < getn(mat) - 1; j++)
		{
			for (int i = j; i < getn(mat); i++)
			{
				if (mat[i][j] != 0)
				{
					mat = ero_swap(mat, j, i);
					break;
				}
			}
			double first = mat[j][j];
			if (first == 0)
				continue;
			for (int i = j + 1; i < getn(mat); i++)
			{
				double c = -mat[i][j] / first;
				mat = ero_sum(mat, j, c, i);
			}
		}
		return mat;

	}

}