#ifndef BAZEL_BUILD_METRICS_DEMO_SRC_BUILD_METRIC_H_
#define BAZEL_BUILD_METRICS_DEMO_SRC_BUILD_METRIC_H_

#include <istream>
#include <string>
#include <vector>

namespace buildmetrics {

struct BuildEvent {
  std::string action;
  std::string target;
  std::string status;
  int duration_ms = 0;
};

struct BuildSummary {
  int total_actions = 0;
  int cache_hits = 0;
  int cache_misses = 0;
  int failures = 0;
  int slow_actions = 0;
  int total_duration_ms = 0;
};

std::vector<BuildEvent> ParseEvents(std::istream& input);
BuildSummary Summarize(const std::vector<BuildEvent>& events, int slow_threshold_ms);
std::string FormatSummary(const BuildSummary& summary);

}  // namespace buildmetrics

#endif  // BAZEL_BUILD_METRICS_DEMO_SRC_BUILD_METRIC_H_
