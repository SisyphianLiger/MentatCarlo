#pragma once
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class PriceHistory {

public:
  explicit PriceHistory(std::string ticker);

  void add_row(std::string_view date, double close);
  void record_dropped_row();
  void reserve(std::size_t rows);

  const std::string &ticker() const;
  const std::vector<std::string> &dates() const;
  const std::vector<double> &close() const;
  std::size_t dropped_rows() const;
  std::size_t size() const;
  bool empty() const;

private:
  std::string ticker_;
  std::vector<std::string> dates_;
  std::vector<double> close_;
  std::size_t dropped_rows_{};
};
