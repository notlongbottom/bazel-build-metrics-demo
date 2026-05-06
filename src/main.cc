#include "src/build_metric.h"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: build_metrics_cli <build_events_file>\n";
    return 1;
  }

  std::ifstream input(argv[1]);
  if (!input) {
    std::cerr << "failed to open input file: " << argv[1] << "\n";
    return 1;
  }

  const std::vector<buildmetrics::BuildEvent> events =
      buildmetrics::ParseEvents(input);
  const buildmetrics::BuildSummary summary =
      buildmetrics::Summarize(events, 1000);

  std::cout << buildmetrics::FormatSummary(summary);
  return 0;
}
