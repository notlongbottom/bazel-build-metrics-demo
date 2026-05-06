#include "src/build_metric.h"

#include <cassert>
#include <sstream>
#include <string>
#include <vector>

int main() {
  std::istringstream input(
      "compile //src:lib cache_hit 100\n"
      "compile //src:main cache_miss 1300\n"
      "test //src:unit failed 900\n");

  const std::vector<buildmetrics::BuildEvent> events =
      buildmetrics::ParseEvents(input);
  const buildmetrics::BuildSummary summary =
      buildmetrics::Summarize(events, 1000);

  assert(events.size() == 3);
  assert(summary.total_actions == 3);
  assert(summary.cache_hits == 1);
  assert(summary.cache_misses == 1);
  assert(summary.failures == 1);
  assert(summary.slow_actions == 1);
  assert(summary.total_duration_ms == 2300);

  const std::string formatted = buildmetrics::FormatSummary(summary);
  assert(formatted.find("cache_hit_rate=33.33%") != std::string::npos);

  return 0;
}
