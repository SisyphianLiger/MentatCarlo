#pragma once
#include "datatype.h"
#include "priceparser.h"
#include <functional>
#include <memory>
#include <unordered_map>

class ParserRegistry {
public:
  using Creator = std::function<std::unique_ptr<PriceParser>()>;

  static ParserRegistry &instance();

  ParserRegistry(const ParserRegistry &) = delete;
  ParserRegistry &operator=(const ParserRegistry &) = delete;

  void add(DataType type, Creator creator);
  std::unique_ptr<PriceParser> make(DataType type) const;

private:
  ParserRegistry();

  std::unordered_map<DataType, Creator> creators_;
};
