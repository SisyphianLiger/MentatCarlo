#include "pricehistory.h"
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

PriceHistory::PriceHistory(std::string ticker) : ticker_{std::move(ticker)} {}

void PriceHistory::add_row(std::string_view date, double close) {
  dates_.emplace_back(date);
  close_.push_back(close);
}

const std::vector<std::string> &PriceHistory::dates() const { return dates_; }
const std::vector<double> &PriceHistory::close() const { return close_; }
const std::string &PriceHistory::ticker() const { return ticker_; }

std::size_t PriceHistory::size() const { return dates_.size(); }
bool PriceHistory::empty() const { return dates_.empty(); }
void PriceHistory::record_dropped_row() { ++dropped_rows_; }
void PriceHistory::reserve(std::size_t rows) {
  dates_.reserve(rows);
  close_.reserve(rows);
}

std::size_t PriceHistory::dropped_rows() const { return dropped_rows_; }
