#pragma once
#include "pricehistory.h"
#include "priceparser.h"
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class FileReader {
public:
  FileReader(std::filesystem::path data_dir,
             std::unique_ptr<PriceParser> data_format);

  std::optional<PriceHistory> load(std::string_view ticker) const;
  std::vector<std::string> list_tickers() const;
  std::optional<PriceHistory>
  load_file(const std::filesystem::path &filepath) const;
  const std::filesystem::path &data_dir() const;

private:
  std::filesystem::path data_dir_;
  std::unique_ptr<PriceParser> data_format_;
};
