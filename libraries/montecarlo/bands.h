#pragma once
#include "simresult.h"
#include <cstddef>
#include <span>
#include <vector>

// Five percentile lines, one value per day (day 0 .. days).
class Bands {
public:
  static Bands from(const SimResult &result);

  std::size_t days() const;
  std::span<const double> p5() const;
  std::span<const double> p25() const;
  std::span<const double> p50() const;
  std::span<const double> p75() const;
  std::span<const double> p95() const;

private:
  Bands(std::vector<double> p5, std::vector<double> p25,
        std::vector<double> p50, std::vector<double> p75,
        std::vector<double> p95);

  std::vector<double> p5_;
  std::vector<double> p25_;
  std::vector<double> p50_;
  std::vector<double> p75_;
  std::vector<double> p95_;
};
