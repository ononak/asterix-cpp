# Copilot instructions

- Use C++20.
- Format C++ source and headers with clang-format using the repository's
  `.clang-format` configuration.
- Add Google Test tests for each class implementation and its meaningful
  behavior and edge cases. Keep tests alongside existing tests in `tests/`.
- Preserve ASTERIX wire compatibility and explicitly reject unsupported or
  malformed input. Update the README when supported functionality changes.
