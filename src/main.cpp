#include <algorithm>
#include <argparse/argparse.hpp>
#include <execution>
// #include <print>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>
#include <vector>

enum class Result { WELLDONE, ALMOST, REPEAT };

Result get_result(const std::vector<int> &v) {
  auto const r = std::reduce(std::execution::par, v.begin(), v.end(), 1,
                             std::multiplies<int>());

  if (r == 1) {
    return Result::WELLDONE;
  } else if (r <= 6) {
    return Result::ALMOST;
  } else {
    return Result::REPEAT;
  }
}

std::atomic<bool> stop{false};
std::mutex mtx;
std::condition_variable cv;
// bool stop = false;

void do_round(int n_cubes, int &counter) {
  thread_local std::random_device rd;
  std::uniform_int_distribution<int> d(1, 6); // Cube representation
  std::vector<int> v(n_cubes);
  thread_local auto round = 0;
  while (stop.load(std::memory_order_acquire) == false) {
    std::generate(std::execution::par, v.begin(), v.end(),
                  [&]() { return d(rd); });

    auto result = get_result(v);
    if (result == Result::WELLDONE) {
      // std::print("Well done at {} steps!\n", round);

      stop.store(true, std::memory_order_release);
      cv.notify_one();
      // stop.notify_one();
      break;
    } else if (result == Result::ALMOST) {
      // std::print("Almost at {}!\n", round);
    }
    round++;
  }
  counter = round;
}

int main(int argc, char *argv[]) {
  argparse::ArgumentParser program("halelluya");

  // clang-format off
  program.add_argument("-n", "--ncubes")
      .default_value(1)
      .scan<'i', int>()
      .help("Number of cubes");

  program.add_argument("-j", "--njobs")
    .default_value(1)
    .scan<'i', int>()
    .help("Number of jobs");
  // clang-format on

  try {
    program.parse_args(argc, argv);
  } catch (const std::exception &e) {
    std::cerr << "error: " << e.what() << std::endl;
    // std::print(stderr, "error: {}\n", e.what());
    return 1;
  }

  auto const n_cubes = program.get<int>("--ncubes");
  auto const n_jobs = program.get<int>("--njobs");

  std::jthread threads[n_jobs];
  int counters[n_jobs];
  std::fill(std::execution::par, counters, counters + n_jobs, 0);

  for (auto i = 0; i < n_jobs; i++) {
    threads[i] = std::jthread(do_round, n_cubes, std::ref(counters[i]));
  }

  std::unique_lock<std::mutex> lk(mtx);
  // stop.wait(false);
  cv.wait(lk, []() { return stop.load(std::memory_order_acquire); });

  // std::print("Counters: ");
  std::cout << "Counters: ";
  for (auto c : counters) {
    // std::print("{}, ", c);
    std::cout << c << ", ";
  }
  // std::println();
  std::cout << std::endl;

  auto const total =
      std::reduce(std::execution::par, counters, counters + n_jobs, 0);
  // std::print("Done in {} steps\n", total);
  std::cout << "Done in " << total << " steps" << std::endl;
  return 0;
}
