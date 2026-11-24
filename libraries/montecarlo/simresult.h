#pragma once
#include <cstddef>
#include <span>
#include <vector>

class SimResult {
public:
  SimResult(std::size_t paths, std::size_t days);

  std::size_t paths() const;
  std::size_t days() const;

  double price(std::size_t path, std::size_t day) const;
  double &price(std::size_t path, std::size_t day);

  std::span<const double> path(std::size_t path_number) const;
  std::span<double> path(std::size_t path_number);

private:
  std::size_t paths_;
  std::size_t days_;
  std::vector<double> prices_;
};
