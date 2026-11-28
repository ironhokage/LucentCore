# Contributing to LucentCore

Thank you for taking an interest in LucentCore. The project is under active development, and its architecture and public interfaces may change.

## Before opening an issue or pull request

- Search existing issues and discussions for the same topic.
- Describe the problem or proposed change clearly.
- For engine changes, identify the affected subsystem and any relevant graphics backend.
- For learning documentation, explain the concept in your own words and link the references used.

## Development setup

Read the build requirements and configure instructions in [README.md](README.md). The project currently uses CMake, C++23, vendored Diligent Engine components, and a system-installed GLFW 3 CMake package.

## Documentation contributions

The `development/` directory is a learning notebook and a resource for other readers.

When adding a learning note:

1. State the question or concept.
2. Explain it in your own words.
3. Include a small example, diagram, or derivation when useful.
4. Link authoritative sources and relevant LucentCore files.
5. Separate confirmed facts from assumptions and open questions.
6. Mark incomplete or historical information honestly.

When documenting an engine system, describe the implementation that exists today. Label planned behavior and proposals clearly; do not describe an unfinished feature as implemented.

## Pull request expectations

- Keep each pull request focused on one concern where practical.
- Explain the motivation and important design choices.
- Identify affected platforms and graphics backends.
- Include build or test results when available. If validation could not be performed, state that explicitly.
- Update relevant documentation when behavior, architecture, or build requirements change.
- Avoid unrelated formatting changes.

## Current testing status

The repository does not yet expose a dedicated first-party automated test suite. Until one is added, contributors should describe the build and manual checks they performed and the environment in which they ran them.
