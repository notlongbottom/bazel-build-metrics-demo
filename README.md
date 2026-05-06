# Bazel Build Metrics Demo

This is a small C++ + Bazel project built for a developer productivity / build systems resume story.

It demonstrates:

- C++ library, binary, and test targets.
- A reproducible Bazel build graph.
- A simple build-log analyzer for cache hits, misses, failures, and slow actions.
- A custom Starlark rule that generates a tiny build dashboard artifact.

## What Bazel Is

Bazel is a build system. It answers questions like:

- Which source files are needed to build this binary?
- Which tests depend on the code I changed?
- Can this output be reused from cache instead of rebuilt?
- Can this action run remotely or in parallel?

Instead of manually compiling files one by one, you describe targets in `BUILD.bazel` files. Bazel builds a dependency graph from those targets and runs only the actions required for the target you requested.

For example:

```bash
bazel build //src:build_metrics_cli
bazel test //src:build_metric_test
bazel run //src:build_metrics_cli -- data/sample_build_events.txt
```

## Project Layout

```text
.
├── MODULE.bazel
├── src
│   ├── BUILD.bazel
│   ├── build_metric.cc
│   ├── build_metric.h
│   ├── build_metric_test.cc
│   └── main.cc
├── data
│   └── sample_build_events.txt
└── tools
    ├── BUILD.bazel
    └── metrics_report.bzl
```

## Useful Bazel Commands

Build everything:

```bash
bazel build //...
```

Run tests:

```bash
bazel test //...
```

Run the CLI:

```bash
bazel run //src:build_metrics_cli -- data/sample_build_events.txt
```

Generate the dashboard artifact:

```bash
bazel build //tools:sample_dashboard
cat bazel-bin/tools/sample_dashboard.txt
```

Inspect dependencies:

```bash
bazel query "deps(//src:build_metrics_cli)"
```

## Resume Bullet You Can Use

Built a small C++ Bazel project that models developer productivity tooling: defined reproducible `cc_library`, `cc_binary`, and `cc_test` targets, implemented build-log metric analysis, and added a custom Starlark rule to generate a build dashboard artifact.
