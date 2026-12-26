#include <vector>
#include <cmath>
#include <random>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <pthread.h>
#include <thread>

namespace muhamadiarov {

  struct ThreadArguments {
    double r;
    std::size_t tests;
    std::size_t seed;
    std::size_t result;
  };

  const std::size_t initial_seed = 1000;

  bool isInside(const double x, const double y, const double r) {
    return x * x + y * y <= r * r;
  }

  std::size_t calc(const double r, const std::size_t tests, const std::size_t seed) {
    std::default_random_engine gen(seed);
    std::uniform_real_distribution<double> dist_x(0.0, r);
    std::uniform_real_distribution<double> dist_y(0.0, r);
    std::size_t result = 0;
    for (std::size_t i = 0; i < tests; ++i) {
      const double x = dist_x(gen);
      const double y = dist_y(gen);
      if (isInside(x, y, r)) {
        ++result;
      }
    }
    return result;
  }

  void* callCalc(void* arguments) {
    ThreadArguments* arg = static_cast<ThreadArguments*>(arguments);
    arg->result = calc(arg->r, arg->tests, arg->seed);
    return nullptr;
  }

  double area(const double r, const std::size_t threads, const std::size_t tests) {
    std::vector<pthread_t> pthreads(threads);
    std::vector<ThreadArguments> args(threads);

    const std::size_t count_of_tests_for_threads = tests / threads;
    const std::size_t remaining = tests % threads;
    std::size_t seed_for_thread = initial_seed;

    for (std::size_t i = 0; i < threads; ++i) {
      const std::size_t tests_for_thread = count_of_tests_for_threads + (i == 0 ? remaining : 0);
      args[i] = ThreadArguments{r, tests_for_thread, seed_for_thread, 0};
      
      int pt = pthread_create(&pthreads[i], nullptr, callCalc, &args[i]);
      if (pt != 0) {
        std::cerr << "pthread_create failed: " << pt << '\n';
        std::exit(1);
      }

      seed_for_thread += 1000;
    }

    for (std::size_t i = 0; i < threads; ++i) {
      pthread_join(pthreads[i], nullptr);
    }

    std::size_t count_of_points = 0;
    for (const ThreadArguments& a : args) {
      count_of_points += a.result;
    }

    return r * r * 4 * count_of_points / tests;
  }

}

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
}
