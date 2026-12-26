#include <iostream>
#include <cstring>
#include <pthread.h>

double area(double r, size_t threads, size_t tests);

size_t calc(double r, size_t tests, size_t seed);

bool isInside(double x, double y, double r);

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "insufficient number of arguments\n";
    return 1;
  }

  double r = 0.0;
  std::size_t tests = 0;

  try {
    std::size_t pos_r = 0;
    r = std::stod(argv[1], &pos_r);
    if (pos_r != std::strlen(argv[1])) {
      std::cerr << "invalid radius: " << argv[1] << '\n';
      return 1;
    }

    std::size_t pos_t = 0;
    tests = std::stoull(argv[2], &pos_t);
    if (pos_t != std::strlen(argv[2])) {
      std::cerr << "invalid tests count: '" << argv[2] << "'\n";
      return 1;
    }
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "arguments must be numbers: " << e.what() << '\n';
    return 1;
  }
  catch (const std::out_of_range& e) {
    std::cerr << "argument out of range: " << e.what() << '\n';
    return 1;
  }

  if (r < 0.0) {
    std::cerr << "radius must be non-negative\n";
    return 1;
  }

  if (tests == 0) {
    std::cerr << "tests count must be positive\n";
    return 1;
  }

  std::size_t cores = std::thread::hardware_concurrency();
  if (cores == 0) {
    cores = 1;
  }

  double result = muhamadiarov::area(r, cores, tests);
  std::cout << result << '\n';

  return 0;
}e
