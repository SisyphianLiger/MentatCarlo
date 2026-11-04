#include "filereader.h"
#include "pricehistory.h"
#include "priceparser.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

FileReader::FileReader(std::filesystem::path data_dir,
                       std::unique_ptr<PriceParser> data_format)
    : data_dir_{std::move(data_dir)}, data_format_{std::move(data_format)} {

  if (!data_format_) {
    throw std::invalid_argument("No Parser has been given");
  }
}

std::optional<PriceHistory> FileReader::load(std::string_view ticker) const {
  const std::string ticker_word{ticker};
  const std::string extension{data_format_->extension()};

  const std::string ticker_name{ticker_word + extension};
  std::filesystem::path filepath = data_dir_ / ticker_name;
  return load_file(filepath);
}

std::optional<PriceHistory>
FileReader::load_file(const std::filesystem::path &filepath) const {

  PriceHistory price_ticker = PriceHistory(filepath.stem().string());
  std::error_code size_ec;
  const auto file_bytes = std::filesystem::file_size(filepath, size_ec);
  if (!size_ec) {
    price_ticker.reserve(file_bytes / 100);
  }

  std::ifstream file{filepath};

  if (!file) {
    return std::nullopt;
  }

  std::string line{};
  std::getline(file, line);

  std::string date_out{};
  double close_out{};

  while (std::getline(file, line)) {

    if (!data_format_->parse_row(line, date_out, close_out) ||
        !std::isfinite(close_out) || close_out <= 0.0) {
      price_ticker.record_dropped_row();
      continue;
    }
    price_ticker.add_row(date_out, close_out);
  }

  if (price_ticker.empty()) {
    return std::nullopt;
  }

  return price_ticker;
}
std::vector<std::string> FileReader::list_tickers() const {

  std::error_code dir_ec;
  std::filesystem::directory_iterator dir{data_dir_, dir_ec};
  std::string_view ext{data_format_->extension()};
  auto tickers =
      dir |
      std::views::filter([ext](const std::filesystem::directory_entry &e) {
        return e.path().extension() == ext && e.is_regular_file();
      }) |
      std::views::transform([](const std::filesystem::directory_entry &e) {
        return e.path().stem().string();
      }) |
      std::ranges::to<std::vector>();

  std::ranges::sort(tickers);

  return tickers;
}
const std::filesystem::path &FileReader::data_dir() const { return data_dir_; }
