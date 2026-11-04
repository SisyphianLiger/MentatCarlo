
#include "fileimport.h"
#include "filereader.h"
#include "formatdetector.h"
#include "parserregistry.h"
#include "pricehistory.h"
#include <expected>
#include <filesystem>
#include <utility>

std::expected<PriceHistory, ImportError>
import_file(const std::filesystem::path &path) {

  std::error_code file_ec;
  if (!std::filesystem::is_regular_file(path, file_ec)) {
    return std::unexpected(ImportError::cannot_open);
  }

  auto valid_path = FormatDetector(ParserRegistry::instance()).detect(path);
  if (!valid_path) {
    return std::unexpected(ImportError::unknown_format);
  }

  auto valid_type = ParserRegistry::instance().make(valid_path.value());
  if (!valid_type) {
    return std::unexpected(ImportError::unsupported_format);
  }

  auto filereader = FileReader(path.parent_path(), std::move(valid_type));

  auto pricehistory = filereader.load_file(path);
  if (!pricehistory) {
    return std::unexpected(ImportError::no_valid_rows);
  }

  return std::move(*pricehistory);
}
