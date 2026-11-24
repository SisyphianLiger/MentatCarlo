#include "estimate.h"
#include <cmath>
#include <functional>
#include <numeric>
#include <optional>

namespace {
constexpr double kTradingDaysPerYear{252.0};
}

Estimate::Estimate(double mu_daily, double sigma_daily, std::size_t sample_size)
    : mu_daily_{mu_daily}, sigma_daily_{sigma_daily},
      sample_size_{sample_size} {}

std::optional<Estimate>
Estimate::from_returns(std::span<const double> returns) {

  auto n = returns.size();

  if (n < 2) {
    return std::nullopt;
  }

  auto mu_drift = std::accumulate(returns.begin(), returns.end(), 0.0) / n;

  double total_spread = std::transform_reduce(
      returns.begin(), returns.end(), 0.0, std::plus<>{},
      [mu_drift](double r) { return std::pow((r - mu_drift), 2); });

  auto sigma_daily = std::sqrt(total_spread / static_cast<double>(n - 1));

  return Estimate{mu_drift, sigma_daily, n};
}

double Estimate::mu_daily() const { return mu_daily_; }
double Estimate::sigma_daily() const { return sigma_daily_; }
double Estimate::mu_annual() const { return mu_daily_ * kTradingDaysPerYear; }
double Estimate::sigma_annual() const {
  return sigma_daily_ * std::sqrt(kTradingDaysPerYear);
}
std::size_t Estimate::sample_size() const { return sample_size_; }
