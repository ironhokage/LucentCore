# LDSL Learning Resources

A starter list, not a required curriculum. Since LDSL's exact purpose is still to be defined, begin with language fundamentals and use the more specialized references only if they fit the eventual design.

## Start with the fundamentals

- [The Cherno — YouTube](https://www.youtube.com/@TheCherno): approachable C++ and game-engine explanations. Choose individual topics and write a short summary in your own words.
- [cppreference](https://en.cppreference.com/w/): authoritative C++ language and standard-library reference; best used to look up specific questions rather than read cover to cover.
- [Crafting Interpreters](https://craftinginterpreters.com/): practical introduction to language design, parsing, and interpreters. Especially useful if LDSL becomes a small scripting or domain-specific language.

## If LDSL needs a compiler or parser

- [LLVM Kaleidoscope tutorial](https://llvm.org/docs/tutorial/): a guided introduction to building a small language and compiler with LLVM. Save this for after the language's purpose and basic syntax are clearer.
- [ANTLR](https://www.antlr.org/): parser-generation tool and documentation, useful if a formal grammar and generated parser make sense.
- [GNU Bison manual](https://www.gnu.org/software/bison/manual/): reference for parser generation; an alternative to explore, not something to learn alongside every other tool.

## Design and architecture

- [Game Programming Patterns](https://gameprogrammingpatterns.com/): free online book on common game-programming structures. Relevant if LDSL is intended to describe or control game/engine behavior.
- [The Rust Programming Language — The Book](https://doc.rust-lang.org/book/): optional reference for ownership and language-design ideas; not a prerequisite for a C++-based project.

## How to use these

1. Start with one question, not a playlist or book marathon.
2. Read or watch a small section, then explain the idea without copying it.
3. Note what the idea could mean for LDSL and what is still uncertain.
4. Do not select a parser, compiler backend, or implementation language until the use case requires that decision.

**Scope note:** these are initial references. Once LDSL's meaning and goals are defined, prune this list and add focused resources. Link to sources rather than copying their content.
