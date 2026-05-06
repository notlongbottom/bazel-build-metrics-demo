#include "src/build_metric.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::ifstream OpenInput(const std::string& path) {
  std::ifstream direct(path);
  if (direct) {
    return direct;
  }

  const char* runfiles_dir = std::getenv("RUNFILES_DIR");
  if (runfiles_dir == nullptr) {
    return std::ifstream();
  }

  const std::vector<std::string> workspace_prefixes = {
      "_main/",
      "bazel_build_metrics_demo/",
  };

  for (const std::string& prefix : workspace_prefixes) {
    std::ifstream runfile(std::string(runfiles_dir) + "/" + prefix + path);
    if (runfile) {
      return runfile;
    }
  }

  return std::ifstream();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: build_metrics_cli <build_events_file>\n";
    return 1;
  }

  std::ifstream input = OpenInput(argv[1]);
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
