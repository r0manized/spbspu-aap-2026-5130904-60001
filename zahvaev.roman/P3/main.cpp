#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>

namespace zahvaev
{
  const std::size_t maxFixedSize = 10000;
  const std::size_t maxSize = std::numeric_limits< std::size_t >::max();
  const int argsCount = 4;
  const int modeArg = 1;
  const int inputArg = 2;
  const int outputArg = 3;
  const int paramsError = 1;
  const int internalError = 2;

  struct MatrixView
  {
    const int * data;
    std::size_t rows;
    std::size_t cols;
  };

  std::istream & readMatrix(std::istream & in, int * matrix, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      if (!(in >> matrix[i]))
      {
        return in;
      }
    }
    in >> std::ws;
    return in;
  }

  bool addLayerToMatrix(int * matrix, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows; ++i)
    {
      for (std::size_t j = 0; j < cols; ++j)
      {
        const std::size_t layer = std::min({i, j, rows - 1 - i, cols - 1 - j});
        if (layer >= static_cast< std::size_t >(std::numeric_limits< int >::max()))
        {
          return false;
        }
        const int offset = static_cast< int >(layer) + 1;
        if (matrix[i * cols + j] > std::numeric_limits< int >::max() - offset)
        {
          return false;
        }
        matrix[i * cols + j] += offset;
      }
    }
    return true;
  }

  long long calcMaxDiagonalSum(const int * matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }
    const std::size_t secondary = cols - 1;
    long long max_sum = 0;
    bool is_found = false;
    for (std::size_t diagonal = 0; diagonal < rows + cols - 1; ++diagonal)
    {
      if (diagonal == secondary)
      {
        continue;
      }
      long long sum = 0;
      for (std::size_t i = 0; i < rows; ++i)
      {
        for (std::size_t j = 0; j < cols; ++j)
        {
          if (i + j == diagonal)
          {
            sum += matrix[i * cols + j];
          }
        }
      }
      if (!is_found || sum > max_sum)
      {
        max_sum = sum;
        is_found = true;
      }
    }
    return max_sum;
  }

  std::ostream & writeResult(std::ostream & o, const MatrixView & m, long long s)
  {
    const std::size_t count = m.rows * m.cols;
    o << m.rows << ' ' << m.cols;
    for (std::size_t i = 0; i < count; ++i)
    {
      o << ' ' << m.data[i];
    }
    o << '\n' << s << '\n';
    return o;
  }
}

int main(int argc, char * argv[])
{
  if (argc != zahvaev::argsCount)
  {
    std::cerr << "Error: wrong number of arguments\n";
    return zahvaev::paramsError;
  }

  const bool isFixed = (std::strcmp(argv[zahvaev::modeArg], "1") == 0);
  const bool isDynamic = (std::strcmp(argv[zahvaev::modeArg], "2") == 0);
  if (!isFixed && !isDynamic)
  {
    std::cerr << "Error: first parameter must be 1 or 2\n";
    return zahvaev::paramsError;
  }

  std::ifstream in(argv[zahvaev::inputArg]);
  std::ofstream out(argv[zahvaev::outputArg]);
  if (!in || !out)
  {
    std::cerr << "Error: cannot open file\n";
    return zahvaev::internalError;
  }

  long long raw_rows = 0;
  long long raw_cols = 0;
  if (!(in >> raw_rows >> raw_cols) || raw_rows < 0 || raw_cols < 0)
  {
    std::cerr << "Error: invalid matrix size\n";
    return zahvaev::internalError;
  }

  const std::size_t rows = static_cast< std::size_t >(raw_rows);
  const std::size_t cols = static_cast< std::size_t >(raw_cols);

  if (cols != 0 && rows > zahvaev::maxSize / sizeof(int) / cols)
  {
    std::cerr << "Error: matrix is too large\n";
    return zahvaev::internalError;
  }

  const std::size_t count = rows * cols;

  if (isFixed && count > zahvaev::maxFixedSize)
  {
    std::cerr << "Error: matrix does not fit into fixed array\n";
    return zahvaev::internalError;
  }

  int fixed_data[zahvaev::maxFixedSize] = {};
  int * dynamic_data = nullptr;
  int * data = fixed_data;

  if (isDynamic)
  {
    dynamic_data = reinterpret_cast< int * >(std::malloc(count * sizeof(int)));
    if (dynamic_data == nullptr && count > 0)
    {
      std::cerr << "Error: not enough memory\n";
      return zahvaev::internalError;
    }
    data = dynamic_data;
  }

  if (!zahvaev::readMatrix(in, data, count) || !in.eof())
  {
    std::free(dynamic_data);
    std::cerr << "Error: invalid matrix content\n";
    return zahvaev::internalError;
  }

  const long long max_sum = zahvaev::calcMaxDiagonalSum(data, rows, cols);

  if (!zahvaev::addLayerToMatrix(data, rows, cols))
  {
    std::free(dynamic_data);
    std::cerr << "Error: integer overflow\n";
    return zahvaev::internalError;
  }

  const zahvaev::MatrixView matrix = {data, rows, cols};
  if (!zahvaev::writeResult(out, matrix, max_sum))
  {
    std::free(dynamic_data);
    std::cerr << "Error: cannot write output file\n";
    return zahvaev::internalError;
  }

  std::free(dynamic_data);

  return 0;
}
