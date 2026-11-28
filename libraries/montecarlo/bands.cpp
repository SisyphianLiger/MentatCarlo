#include "bands.h"
#include "percentile.h"
#include <utility>

Bands::Bands(std::vector<double> p5, std::vector<double> p25,
             std::vector<double> p50, std::vector<double> p75,
             std::vector<double> p95)
    : p5_{p5}, p25_{p25}, p50_{p50}, p75_{p75}, p95_{p95} {}

std::size_t Bands::days() const { return p25_.size() - 1; }
std::span<const double> Bands::p5() const { return p5_; }
std::span<const double> Bands::p25() const { return p25_; }
std::span<const double> Bands::p50() const { return p50_; }
std::span<const double> Bands::p75() const { return p75_; }
std::span<const double> Bands::p95() const { return p95_; }

Bands Bands::from(const SimResult &result) {
  const std::size_t width = result.days() + 1;
  std::vector<double> p5(width), p25(width), p50(width), p75(width), p95(width);

  std::vector<double> column(result.paths());

  for (std::size_t t = 0; t < width; ++t) {
    for (std::size_t p = 0; p < result.paths(); ++p) {
      column[p] = result.price(p, t);
    }
    p5[t] = percentile(column, 0.05);
    p25[t] = percentile(column, 0.25);
    p50[t] = percentile(column, 0.50);
    p75[t] = percentile(column, 0.75);
    p95[t] = percentile(column, 0.95);
  }

  return Bands{std::move(p5), std::move(p25), std::move(p50), std::move(p75),
               std::move(p95)};
}
