# Copilot instructions

- Use C++20.
- Format C++ source and headers with clang-format using the repository's
  `.clang-format` configuration.
- Order includes with the corresponding/project header first, followed by
  third-party and standard-library headers; sort each group alphabetically and
  separate groups with blank lines.
- Remove unused includes and include headers directly instead of relying on
  transitive includes.
- Add `#ifndef`/`#define` include guards to every header file.
- Name types with `PascalCase`, functions with `lowerCamelCase`, and variables
  and data members with `snake_case`. Name constants with `kPascalCase`, and
  write acronyms as words in type names and lowercase in identifiers unless
  ASTERIX wire naming requires otherwise.
- Name ASTERIX data-item fields using the identifiers in the applicable
  specification (for example, `NOGO` becomes `nogo`), adapted to `snake_case`.
- During code reviews, flag inconsistencies with the repository's naming and
  coding-style conventions, with specific file locations.
- Add Google Test tests for each class implementation and its meaningful
  behavior and edge cases. Keep tests alongside existing tests in `test/`.
- Add round-trip tests when applicable, alongside known-byte and error tests.
- Start test source file names with `Test`.
- Preserve ASTERIX wire compatibility and explicitly reject unsupported or
  malformed input. Update the README when supported functionality changes.
- Verify wire bit positions and masks against the applicable ASTERIX
  specification before suggesting or implementing them.
