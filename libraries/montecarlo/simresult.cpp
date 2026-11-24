#include "simresult.h"
#include <span>

SimResult::SimResult(std::size_t paths, std::size_t days)
    : paths_{paths}, days_{days}, prices_((paths * (days + 1)), 0.0) {}

std::size_t SimResult::paths() const { return paths_; }
std::size_t SimResult::days() const { return days_; }

double SimResult::price(std::size_t path, std::size_t day) const {
  return prices_[path * (days_ + 1) + day];
}

double &SimResult::price(std::size_t path, std::size_t day) {
  return prices_[path * (days_ + 1) + day];
}

std::span<const double> SimResult::path(std::size_t path) const {
  std::span<const double> span_of_path = prices_;
  return span_of_path.subspan(path * (days_ + 1), (days_ + 1));
}

std::span<double> SimResult::path(std::size_t path) {
  std::span<double> span_of_path = prices_;
  return span_of_path.subspan(path * (days_ + 1), (days_ + 1));
}
