#include "simulate.h"
#include "simresult.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <numeric>
#include <random>
#include <ranges>
#include <span>

SimResult simulate(const SimParams &params) {

  std::mt19937_64 engine{params.seed()};
  std::normal_distribution<double> stats{0.0, 1.0};
  SimResult localSim = {params.paths(), params.days()};
  std::ranges::for_each(
      std::views::iota(0uz, localSim.paths()), [&](std::size_t p) {
        auto row = localSim.path(p);
        row.front() = params.start_price();
        std::ranges::generate(row.subspan(1), [&]() {
          return std::exp(params.mu_daily() +
                          (params.sigma_daily() * stats(engine)));
        });
        std::partial_sum(row.begin(), row.end(), row.begin(),
                         std::multiplies<>{});
      });
  return localSim;
}
