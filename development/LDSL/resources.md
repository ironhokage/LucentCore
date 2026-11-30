# LDSL Language-Making Resources

A broad reference map for learning how to design and implement LDSL. No one needs to read everything: use the **learning path** first, then consult the topic sections when a question comes up. LDSL is intended for gameplay logic and the connections between gameplay and presentation (animation, cutscenes, materials, effects, and related assets); these are research areas, not settled design decisions.

## A practical learning path

1. **[Crafting Interpreters](https://craftinginterpreters.com/)** — recommended main course. Covers language design, scanning, parsing, ASTs, interpretation, environments, control flow, and runtime concepts with approachable examples.
2. **[Writing An Interpreter In Go](https://interpreterbook.com/)** — another guided, hands-on interpreter implementation. Use it as an alternative or to compare approaches; learning Go is not a prerequisite for understanding the ideas.
3. **[Language Implementation Patterns](https://pragprog.com/titles/tpdsl/language-implementation-patterns/)** — a pattern-oriented reference for parsers, trees, symbol tables, interpreters, and translators. Better as a companion/reference than a first book.
4. **[LLVM Kaleidoscope tutorial](https://llvm.org/docs/tutorial/)** — later exploration if LDSL has a reason to compile to native code or use LLVM. Not required to build a useful first language.
5. **Build a tiny vertical slice:** write a small LDSL example, define its grammar, parse it, report errors, and make it do one harmless, observable thing in a toy host. Keep it separate from LucentCore until the concepts are clear.

## 1. Language purpose, design, and DSL thinking

- **[Martin Fowler — Domain-Specific Languages](https://martinfowler.com/books/dsl.html)** — why DSLs exist, their trade-offs, and ways to design them.
- **[Martin Fowler — Language Workbenches](https://martinfowler.com/articles/languageWorkbench.html)** — overview of tools and approaches for building languages.
- **[Domain-Specific Languages (book site)](https://dslbook.org/)** — broad treatment of DSL design and implementation.
- **[The Pragmatic Programmer](https://pragprog.com/titles/tpp20/the-pragmatic-programmer-20th-anniversary-edition/)** — useful general engineering habits; not a language-building manual.

Questions to keep in your notes: Who writes LDSL? What tasks should be concise? What should remain in engine code or art tools? Is the language declarative (describing desired behavior), imperative (steps), or a mixture? What should be easy to validate before running?

## 2. Grammars, lexing, parsing, and syntax trees

- **[Crafting Interpreters — front end](https://craftinginterpreters.com/contents.html)** — scanning, representing code, and parsing.
- **[ANTLR](https://www.antlr.org/)** and its **[documentation](https://github.com/antlr/antlr4/blob/master/doc/index.md)** — grammar-based parser generation and tooling.
- **[GNU Bison manual](https://www.gnu.org/software/bison/manual/)** — parser-generator reference; especially useful for learning parser concepts and grammar conflicts.
- **[Parsing Techniques: A Practical Guide](https://www.springer.com/gp/book/9780387202488)** — deeper reference on parsing methods.
- **[PEG — Parsing Expression Grammars](https://bford.info/pub/lang/peg/)** — paper introducing PEGs, a useful alternative way to think about grammars.
- **[Tree-sitter](https://tree-sitter.github.io/tree-sitter/)** — incremental parsing, especially relevant to editor support and keeping syntax trees updated as text changes.

Learn the distinctions: tokens are not syntax trees; parsing structure is not the same as checking meaning; a grammar describes form, not necessarily what a program does.

## 3. Meaning, names, types, and validation

- **[Crafting Interpreters — resolving and interpreting](https://craftinginterpreters.com/contents.html)** — environments, scope, variables, and execution.
- **[Types and Programming Languages](https://mitpress.mit.edu/9780262162098/types-and-programming-languages/)** — foundational type-system reference; advanced, so use selectively.
- **[Software Foundations](https://softwarefoundations.cis.upenn.edu/)** — rigorous material on programming-language foundations and semantics; optional deep study.
- **[The Rust Book](https://doc.rust-lang.org/book/)** — useful for studying ownership, borrowing, and safety concepts that may inform LDSL goals. It does not imply LDSL should copy Rust’s design.
- **[Rustonomicon](https://doc.rust-lang.org/nomicon/)** — advanced reference on Rust’s unsafe and memory model; not a starting point.

For LDSL, investigate separately: name resolution, types (if any), asset-reference validation, event names, and whether errors can be caught before a scene/game runs. “Rust-like safety” needs concrete rules; it is not one feature.

## 4. Interpreters, compilers, and execution models

- **[Crafting Interpreters](https://craftinginterpreters.com/)** — tree-walk interpretation and bytecode VM, with a clear progression.
- **[LLVM tutorial](https://llvm.org/docs/tutorial/)** — compiler construction using LLVM.
- **[QBE](https://c9x.me/compile/)** — a smaller compiler backend to explore conceptually if native code generation ever becomes relevant.
- **[WebAssembly documentation](https://webassembly.org/)** — another possible compilation/runtime target to research, not a recommendation for LDSL.
- **[Bytecode Alliance](https://bytecodealliance.org/)** — ecosystem material around WebAssembly runtimes and embedding.

A language can also translate into engine commands, data, or an existing scripting runtime. Native compilation is only one possible execution strategy.

## 5. Runtime, embedding, and host-engine integration

- **[Lua — reference manual](https://www.lua.org/manual/5.4/)** — a compact embeddable language; study its host integration and C API.
- **[Lua — programming in Lua](https://www.lua.org/pil/)** — approachable explanations of Lua’s language and runtime.
- **[Wren](https://wren.io/)** — small embeddable scripting language; useful for studying an embedding-oriented design.
- **[ChaiScript](https://chaiscript.com/)** — C++-oriented embedded scripting; relevant as a case study, not a required dependency.
- **[AngelScript](https://www.angelcode.com/angelscript/)** — embedded scripting with a C++ host API.
- **[Squirrel](https://www.squirrel-lang.org/)** — lightweight scripting language designed for embedding.
- **[Godot GDScript documentation](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/index.html)** — an engine-integrated language; study how language features fit editor and engine workflows.

Compare how each system exposes host objects, functions, assets, errors, and lifetime boundaries. Avoid binding every internal engine detail directly into a script API.

## 6. Game scripting and gameplay/presentation references

These are useful case studies for how games connect scripts, events, assets, and authored content. Their designs are examples to study, not templates LDSL must copy.

- **[Unreal Engine — Gameplay Ability System](https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-ability-system-for-unreal-engine)** — gameplay abilities, effects, attributes, and event-driven interactions.
- **[Unreal Engine — Sequencer](https://dev.epicgames.com/documentation/en-us/unreal-engine/cinematics-and-movie-making-in-unreal-engine)** — authored cinematic timelines and coordination of actors/tracks.
- **[Unity — Timeline](https://docs.unity3d.com/Manual/TimelineSection.html)** — cinematic, animation, audio, and event sequencing.
- **[Unity — Animation](https://docs.unity3d.com/Manual/AnimationSection.html)** — animation systems and state-driven workflows.
- **[Godot — Animation](https://docs.godotengine.org/en/stable/tutorials/animation/index.html)** — animation players, animation trees, and authored animation workflows.
- **[Godot — Signals](https://docs.godotengine.org/en/stable/getting_started/step_by_step/signals.html)** — event connections and decoupling systems.
- **[Ink](https://www.inklestudios.com/ink/)** and **[Ink documentation](https://github.com/inkle/ink/blob/master/Documentation/WritingWithInk.md)** — a focused narrative scripting language; useful for studying author-friendly syntax and runtime integration.
- **[Yarn Spinner](https://yarnspinner.dev/)** — dialogue scripting and game integration.
- **[Ren'Py documentation](https://www.renpy.org/doc/html/)** — a game-oriented scripting environment with dialogue and scene flow.

For LDSL’s intended area, look closely at event flow, asset references, timelines, state transitions, and how authors preview/debug behavior. Don’t assume gameplay, animation, cutscenes, and materials should all use the same abstraction.

## 7. Hot reload, incremental work, and state

- **[Tree-sitter](https://tree-sitter.github.io/tree-sitter/)** — incremental syntax parsing; useful for editor responsiveness, though it does not solve runtime hot reload.
- **[Live++](https://liveplusplus.tech/)** — C++ live coding/hot-reload technology; study the problem space and constraints.
- **[Unreal Engine Live Coding](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-live-coding-to-recompile-unreal-engine-applications-at-runtime)** — engine live coding workflow.
- **[Unity — entering Play Mode options](https://docs.unity3d.com/Manual/ConfigurableEnterPlayMode.html)** — an example of reducing iteration time by controlling reload behavior.

Hot reload is not just “re-run the parser.” Research what happens to active gameplay state, running timelines, object references, and changed assets when a script changes. Begin by defining what can safely update and what must restart.

## 8. Diagnostics, testing, and language tooling

- **[Crafting Interpreters — error handling](https://craftinginterpreters.com/)** — approachable examples of reporting and recovering from errors.
- **[Language Server Protocol](https://microsoft.github.io/language-server-protocol/)** — standard interface for editor features such as diagnostics, completion, hover, and navigation.
- **[VS Code language extension guide](https://code.visualstudio.com/api/language-extensions/overview)** — a practical entry point for syntax highlighting and editor support.
- **[TextMate grammars](https://macromates.com/manual/en/language_grammars)** — commonly used for syntax highlighting; highlighting is not parsing or validation.
- **[Tree-sitter](https://tree-sitter.github.io/tree-sitter/)** — parsing support often used by editors and code navigation tools.
- **[GoogleTest](https://google.github.io/googletest/)** — C++ testing framework, if useful for testing an implementation.
- **[Property-based testing with RapidCheck](https://github.com/emil-e/rapidcheck)** — test ideas across many generated inputs; useful for parser robustness.
- **[Fuzzing with libFuzzer](https://llvm.org/docs/LibFuzzer.html)** — later-stage technique for finding crashes and parser edge cases.

Test not only valid examples, but also malformed syntax, unknown assets/events, duplicate names, and errors with useful source locations.

## 9. Data formats and asset pipelines

- **[JSON](https://www.json.org/)** and **[TOML](https://toml.io/)** — examples of data-oriented formats; compare their constraints with a language intended to express behavior.
- **[YAML specification](https://yaml.org/spec/)** — another data format to understand, especially its complexity and authoring trade-offs.
- **[ glTF 2.0 specification](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html)** — a concrete example of a structured asset format with animation and material data.
- **[OpenUSD documentation](https://openusd.org/release/index.html)** — scene description, composition, and asset-pipeline concepts; broad and advanced.
- **[MaterialX](https://materialx.org/)** — material description and interchange; useful background when considering whether LDSL should reference materials or define them.

A key boundary to investigate: should LDSL *reference* authored assets and sequence them, or should it also define asset data? Those are different jobs.

## 10. Implementation-language and tooling references

Choose these only after the language concepts and first use case are clearer.

- **[Rust Book](https://doc.rust-lang.org/book/)** — Rust fundamentals.
- **[The Rustonomicon](https://doc.rust-lang.org/nomicon/)** — advanced Rust details.
- **[C++ reference](https://en.cppreference.com/)** — C++ language and library reference.
- **[CMake tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)** — build-system basics for C++ projects.
- **[LLVM documentation](https://llvm.org/docs/)** — compiler infrastructure reference.
- **[ANTLR](https://www.antlr.org/)** / **[Bison](https://www.gnu.org/software/bison/)** — parser generators to compare after learning grammar and parsing fundamentals.

## Suggested topic sequence for notes

1. **Purpose and examples:** write several tiny LDSL-like examples for gameplay, animation, cutscenes, and material changes.
2. **Grammar:** decide what makes each example syntactically valid; learn tokens and parsing.
3. **Representation:** learn ASTs or another structured representation.
4. **Meaning:** define names, events, asset references, types/validation, and execution.
5. **Diagnostics:** make invalid examples explain what went wrong and where.
6. **Host boundary:** decide what LDSL asks LucentCore to do versus what the engine implements.
7. **Runtime and safety:** define capabilities, state, resource lifetime, and restrictions.
8. **Iteration:** explore editor tooling, reload behavior, and tests after the basic execution model exists.

## How to study without rushing

- A 30-minute session can be reading, taking notes, sketching syntax, or testing one tiny idea; coding is not required every day.
- After a topic, summarize it in your own words and connect it to one LDSL example.
- Keep three categories in your notes: **general language concepts**, **possible LDSL choices**, and **questions/trade-offs still open**.
- Do not try to finish every resource. Read the main path, then follow questions.
- Link to sources rather than copying their content.

**Scope note:** LDSL is a proposed language for LucentCore and is not implemented yet. The goal is to investigate a language for gameplay logic and gameplay-to-presentation orchestration; syntax, implementation strategy, safety model, and hot-reload behavior remain open.
