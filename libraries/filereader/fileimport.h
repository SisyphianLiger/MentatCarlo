#pragma once

#include "pricehistory.h"
#include <expected>
#include <filesystem>

enum class ImportError {
  cannot_open,
  unknown_format,
  unsupported_format,
  no_valid_rows
};

std::expected<PriceHistory, ImportError>
import_file(const std::filesystem::path &);
