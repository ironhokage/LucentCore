# LDSL Development

A planning and learning area for LDSL, a proposed domain-specific language (DSL) for LucentCore. This folder currently contains documentation only; no implementation has been added.

## Current vision

These are goals to explore, not guarantees or settled technical decisions:

- **Safety:** aim for strong safety properties, inspired by Rust. Define what kinds of mistakes LDSL should prevent and whether checks happen at compile time, runtime, or both.
- **Performance:** aim for performance suitable for engine workloads; measure real use cases before choosing an implementation strategy.
- **Hot reloading:** make iteration fast and understandable, while defining what can safely change while the engine is running and what happens to existing state.
- **Readable, flexible syntax:** make common engine tasks concise and clear without allowing syntax rules to become inconsistent or surprising.

These goals can conflict. For example, hot-reloading code that changes data layouts or state may be harder than reloading a simple script. The language's intended domain and first use case will help determine the right trade-offs.

## What a DSL is

A domain-specific language is designed to express a particular kind of task clearly. For an engine, that might eventually mean describing game objects, scenes, materials, gameplay rules, or scripts—but LDSL's actual domain is still an open design decision.

Making LDSL means designing its purpose and rules, then building a program that reads LDSL text and gives it meaning. You can implement the lexer/parser yourself for a small first version, or use a parser-generation tool later. "From scratch" does not require writing every supporting tool or compiler component yourself.

## A gradual path

1. **Define the domain:** identify one real engine task that would be nicer to express in LDSL than in C++ or existing data formats.
2. **Choose a tiny first example:** write a few pretend LDSL lines and specify their intended behavior.
3. **Learn the pipeline:** source text → lexer/tokenizer → parser → representation (such as an AST) → execution, interpretation, or code generation.
4. **Build a tiny prototype:** start with deliberately small syntax and clear errors. A parser that handles one useful example is a valid first milestone.
5. **Investigate safety and execution:** decide what the language should prevent, and whether it is interpreted, compiled, or initially just parsed into data.
6. **Explore hot reload with a narrow case:** first reload a simple script or configuration, then identify the state and compatibility problems before expanding.
7. **Connect it to the engine:** once the standalone prototype works, decide how LDSL calls engine functionality or produces engine data.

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
- What safety guarantees should it provide?
- What does hot-reloading need to support, and what state must survive reloads?
- How should performance be measured for its intended workloads?
- How should it relate to LucentCore?
- Which implementation language and parser approach fit the goals?
