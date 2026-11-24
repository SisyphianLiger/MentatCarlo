#pragma once
#include <cstddef>
#include <cstdint>

class SimParams {
public:
  SimParams(double start_price, double mu_daily, double sigma_daily,
            std::size_t paths, std::size_t days, std::uint64_t seed);

  double start_price() const;
  double mu_daily() const;
  double sigma_daily() const;
  std::size_t paths() const;
  std::size_t days() const;
  std::uint64_t seed() const;

private:
  double start_price_;
  double mu_daily_;
  double sigma_daily_;
  std::size_t paths_;
  std::size_t days_;
  std::uint64_t seed_;
};
