#pragma once
#include <span>

// Rearranges `values`, which is why the span isn't const.
// Throws std::invalid_argument if values is empty or q is outside [0, 1].
double percentile(std::span<double> values, double q);
