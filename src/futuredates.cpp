#include <__chrono/duration.h>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <vector>

std::vector<double> future_dates(double last_x, std::size_t days) {

  std::vector<double> futures{};
  futures.reserve(days + 1);
  futures.push_back(last_x);

  double seconds = std::floor(last_x / 86400);

  auto day =
      std::chrono::sys_days{std::chrono::days{static_cast<int>(seconds)}};

  while (futures.size() < days + 1) {
    day += std::chrono::days{1};
    auto cmp_day = std::chrono::weekday{day};
    if (cmp_day == std::chrono::Saturday || cmp_day == std::chrono::Sunday) {
      continue;
    } else {
      futures.push_back(std::chrono::duration_cast<std::chrono::seconds>(
                            day.time_since_epoch())
                            .count());
    }
  }
  return futures;
}
