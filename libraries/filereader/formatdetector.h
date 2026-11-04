#pragma once

#include "datatype.h"
#include "parserregistry.h"
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

class FormatDetector {

public:
  explicit FormatDetector(const ParserRegistry &);

  std::optional<DataType> detect(const std::filesystem::path &) const;

private:
  std::optional<DataType>
  data_processor(const std::filesystem::path &,
                 const std::vector<std::string> &) const;
  const ParserRegistry &registry_;
};
