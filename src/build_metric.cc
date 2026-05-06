#include "src/build_metric.h"

#include <iomanip>
#include <sstream>

namespace buildmetrics {

std::vector<BuildEvent> ParseEvents(std::istream& input) {
  std::vector<BuildEvent> events;
  std::string action;
  std::string target;
  std::string status;
  int duration_ms = 0;

  while (input >> action >> target >> status >> duration_ms) {
    events.push_back(BuildEvent{
        .action = action,
        .target = target,
        .status = status,
        .duration_ms = duration_ms,
    });
  }

  return events;
}

BuildSummary Summarize(const std::vector<BuildEvent>& events, int slow_threshold_ms) {
  BuildSummary summary;
  summary.total_actions = static_cast<int>(events.size());

  for (const BuildEvent& event : events) {
    summary.total_duration_ms += event.duration_ms;

    if (event.status == "cache_hit") {
      ++summary.cache_hits;
    } else if (event.status == "cache_miss") {
      ++summary.cache_misses;
    } else if (event.status == "failed") {
      ++summary.failures;
    }

    if (event.duration_ms >= slow_threshold_ms) {
      ++summary.slow_actions;
    }
  }

  return summary;
}

std::string FormatSummary(const BuildSummary& summary) {
  std::ostringstream output;
  const double hit_rate =
      summary.total_actions == 0
          ? 0.0
          : (100.0 * static_cast<double>(summary.cache_hits) /
             static_cast<double>(summary.total_actions));

  output << "Build Metrics Summary\n";
  output << "total_actions=" << summary.total_actions << "\n";
  output << "cache_hits=" << summary.cache_hits << "\n";
  output << "cache_misses=" << summary.cache_misses << "\n";
  output << "failures=" << summary.failures << "\n";
  output << "slow_actions=" << summary.slow_actions << "\n";
  output << "total_duration_ms=" << summary.total_duration_ms << "\n";
  output << "cache_hit_rate=" << std::fixed << std::setprecision(2) << hit_rate
         << "%\n";

  return output.str();
}

}  // namespace buildmetrics
