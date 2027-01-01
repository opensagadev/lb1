# Notes on functions

One file per function, `<addr>.md`: what was tried, what blocks it. `make brief FUNC=0x...` shows it.

What is true of more than one function has another place:

| what | where |
|---|---|
| this game: its files, types and the binary | [`docs/game.md`](../game.md), [`docs/types.md`](../types.md) |
| the engine, in every TT game | [`notes/engine/`](https://github.com/opensagadev/decomp-tools/tree/main/notes/engine) of decomp-tools |
| what makes VC8 emit the original's bytes | [`notes/`](https://github.com/opensagadev/decomp-tools/tree/main/notes) of decomp-tools |

Write a note when you stop on something half done, or learn something the next person would otherwise rediscover. Keep it
short, and say how sure you are at the start of the line:

- `[confirmed]` seen in a match or a compiler test (say which address)
- `[likely]` strong evidence, not proven
- `[guess]` a hunch worth checking
- `[open]` a question nobody has answered

Wrong note? Fix it or delete it. A note is for a function that isn't matched yet: once it is, delete the note, or keep what
still holds and add `- [confirmed] matched: <what did it>` (`make check` fails on a matched function's note that doesn't
say so).
