# LDSL Development

A planning and learning area for LDSL, a proposed domain-specific language (DSL) for LucentCore. This folder currently contains documentation only; no implementation has been added.

## What a DSL is

A domain-specific language is designed to express a particular kind of task clearly. For an engine, that might eventually mean describing game objects, scenes, materials, gameplay rules, or scripts—but LDSL's actual domain is still an open design decision.

Making LDSL means designing its purpose and rules, then building a program that reads LDSL text and gives it meaning. You can implement the lexer/parser yourself for a small first version, or use a parser-generation tool later. "From scratch" does not require writing every supporting tool or compiler component yourself.

## A gradual path

1. **Define the domain:** identify one real engine task that would be nicer to express in LDSL than in C++ or existing data formats.
2. **Choose a tiny first example:** write a few lines of hypothetical LDSL and explain exactly what they should mean.
3. **Learn the pipeline:** source text → lexer/tokenizer → parser → representation (such as an AST) → execution, interpretation, or code generation.
4. **Build a tiny prototype:** start with a deliberately small syntax and clear errors. A parser that handles one useful example is a valid first milestone.
5. **Connect it to the engine:** only after the standalone prototype works, decide how LDSL calls engine functionality or produces engine data.

These are stages, not a deadline or a requirement to build a full compiler immediately.

## Learning approach

- Learn one relevant topic at a time; summarize it in your own words.
- Connect each topic to a possible LDSL design decision, marking assumptions as open questions.
- Use The Cherno selectively for C++ and engine concepts that support the implementation. It is not a prerequisite for language design or parsing.
- Revisit decisions as understanding improves; there is no need to rush into coding every day.

## Contents

- [Resources](resources.md) — starting references and learning materials
- Design notes and roadmap — to be added as decisions become clear

## Open questions

- What does LDSL stand for, and what exact domain should it cover?
- What is its first useful use case?
- Should it be interpreted, compiled, or initially just parsed into data?
- How should it relate to LucentCore?
- Which implementation language and parser approach fit the goals?
