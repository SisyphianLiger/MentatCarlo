#include "simparams.h"
#include <cmath>
#include <stdexcept>

SimParams::SimParams(double start_price, double mu_daily, double sigma_daily,
                     std::size_t paths, std::size_t days, std::uint64_t seed)
    : start_price_{start_price}, mu_daily_{mu_daily}, sigma_daily_{sigma_daily},
      paths_{paths}, days_{days}, seed_{seed} {

  if (!std::isfinite(start_price) || start_price <= 0) {
    throw std::invalid_argument{"Invalid Start Price must be greater than 0"};
  }

  if (!std::isfinite(mu_daily)) {
    throw std::invalid_argument{"Invalid μ: Not Finite"};
  }
  if (!std::isfinite(sigma_daily) || sigma_daily < 0) {
    throw std::invalid_argument{"Invalid σ: Not Finite or Negative Value"};
  }
  if (paths == 0) {
    throw std::invalid_argument{"Invalid Paths: Paths must be greater than 0"};
  }
  if (days == 0) {
    throw std::invalid_argument{"Invalid days: Days must be greater than 0"};
  }
}

double SimParams::start_price() const { return start_price_; }
double SimParams::mu_daily() const { return mu_daily_; }
double SimParams::sigma_daily() const { return sigma_daily_; }
std::size_t SimParams::paths() const { return paths_; }
std::size_t SimParams::days() const { return days_; }
std::uint64_t SimParams::seed() const { return seed_; }
