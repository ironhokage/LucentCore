# LDSL Language-Making Resources

A starter list for learning how to design and implement a small language. These are references, not a checklist to complete. Start with one main resource and use the others when a specific question comes up.

## Recommended starting path

1. **[Crafting Interpreters](https://craftinginterpreters.com/)** — the main starting resource. Explains language design, scanning/lexing, parsing, syntax trees, interpretation, and runtime concepts through a small language. You can read and take notes before implementing each chapter.
2. **[Writing An Interpreter In Go](https://interpreterbook.com/)** — an alternative hands-on path that builds an interpreter step by step. You do not need to learn Go just to understand the concepts; use it as a reference if the examples are helpful.
3. **[LLVM Kaleidoscope tutorial](https://llvm.org/docs/tutorial/)** — explore later if LDSL needs compilation and you want to understand a compiler pipeline and LLVM. It is not a prerequisite for a first parser or interpreter.

## Useful references and tools

- **[ANTLR](https://www.antlr.org/)** — a parser generator. Useful to investigate after you understand grammars and parsing; you do not need it to make a first language.
- **[GNU Bison manual](https://www.gnu.org/software/bison/manual/)** — parser-generator reference and an alternative approach. Treat it as a lookup resource, not a book to read front to back.
- **[LLVM documentation](https://llvm.org/docs/)** — reference for compiler infrastructure if a future LDSL design actually needs LLVM.
- **[Crafting Interpreters: repository](https://github.com/munificent/craftinginterpreters)** — source code accompanying the book, useful for comparing an explanation with a working implementation.

## Topics to learn in order

- Language purpose and examples: what problem does the language express?
- Syntax and grammar: what are valid programs?
- Lexer/scanner: how source text becomes tokens.
- Parser: how tokens become a structured representation, often an abstract syntax tree (AST).
- Meaning and execution: interpreting the AST, generating code, or translating to data.
- Diagnostics: reporting understandable errors with source locations.
- Runtime and safety: what programs may do, what the language prevents, and how values and memory are handled.
- Integration and iteration: how the language connects to its host engine, including what hot reload should preserve.

## How to use these

- Start with one small question or chapter; summarize the idea in your own words.
- Try tiny examples on paper before writing an implementation.
- Keep LDSL-specific ideas separate from facts learned about language implementation.
- Do not choose a parser generator, compiler backend, or implementation language until a concrete use case calls for it.

**Scope note:** LDSL's exact domain and first use case are still open. Once those are defined, narrow this list to the concepts and tools that support them. Link to sources rather than copying their content.
