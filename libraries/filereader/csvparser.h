#pragma once
#include "priceparser.h"
#include <string_view>
#include <vector>

class CsvParser final : public PriceParser {

public:
  DataType type() const override;
  std::string_view extension() const override;

protected:
  std::vector<std::string_view>
  split_fields(std::string_view line) const override;
};
