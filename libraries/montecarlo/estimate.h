#pragma once
#include <cstddef>
#include <optional>
#include <span>

class Estimate {
public:
  static std::optional<Estimate> from_returns(std::span<const double> returns);

  double mu_daily() const;
  double sigma_daily() const;
  double mu_annual() const;
  double sigma_annual() const;
  std::size_t sample_size() const;

private:
  Estimate(double mu_daily, double sigma_daily, std::size_t sample_size);

  double mu_daily_;
  double sigma_daily_;
  std::size_t sample_size_;
};
