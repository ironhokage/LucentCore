# Development Documentation

This directory has two connected purposes:

1. **Track the learning behind LucentCore.** Record what is being studied, what is understood, what remains unclear, and how ideas are tested in the engine.
2. **Help other people learn.** Turn useful discoveries into explanations that a new contributor can follow without needing the full conversation or history behind the project.

It is both a personal engineering notebook and a public-facing technical knowledge base. It is not a replacement for the source code: when implementation details and notes disagree, the current source code is the authority.

## Start here

| Area | What belongs here |
| --- | --- |
| [Learning](learning/README.md) | Concepts, notes, research, resources, questions, and experiments |
| [Project](project/README.md) | Architecture, design decisions, systems, and examples |
| [LDSL](LDSL/README.md) | LDSL planning, learning notes, and resource index |
| [Templates](templates/README.md) | Reusable formats for notes, resources, and troubleshooting records |

## How to use the learning notes

A useful note should show the path from unfamiliar concept to practical understanding. It does not need to be an academic paper, but it should be accurate and understandable.

When it makes sense, include:

- **What it is:** define the concept in your own words.
- **Why it matters:** explain the problem it solves.
- **How it works:** describe the important mechanism, with a small example or diagram.
- **LucentCore connection:** point to the system or source files where the idea applies.
- **What you learned:** record what became clearer and what changed in your understanding.
- **Open questions:** keep unresolved details visible instead of guessing.
- **Sources:** link the material used and distinguish a source's explanation from your own conclusions.

Not every note needs every section. Prefer a short explanation that is genuinely understood over a long page copied from a tutorial.

## Suggested learning cycle

1. Write down the question or problem.
2. Find a reliable explanation or reference.
3. Explain the concept in your own words.
4. Test it with a small example or an engine change when practical.
5. Record the result, mistakes, and remaining questions.
6. Revisit the note when the implementation changes.

## For contributors and readers

You do not need to follow the author's exact learning order. Use the topic indexes in [Learning](learning/README.md), then follow the links to the notes, references, and experiments that interest you. If an explanation is unclear or outdated, improve it and link the relevant code or source.
