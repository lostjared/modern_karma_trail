# Karma Trail

Karma Trail is a small C++ terminal experiment. It remembers what you type, shows the accumulated trail after each entry, and picks up where you left off the next time you run it. Type `break` to escape the loop.

## What Karma Trail means to me

> Karma Trail\
> Simple Concept
>
> Coma
>
> When you break the infinite while loop\
> you branch out to the greater reality
>
> — Jared Bruni

I wrote the original Karma Trail after emerging from a coma. I was trying to describe an experience I had trouble putting into everyday words, so I turned to the language I knew from programming. The infinite loop represents a closed state of consciousness that feels like the whole of reality while you're inside it. Breaking the loop represents the sudden transition out of that state. By “the greater reality,” I mean becoming aware of a larger world beyond what had seemed complete.

I named the container `Per`, short for *persistent*. Each line added to the trail stands for an action or experience whose consequences become part of a continuing record. When the program leaves the loop, it saves what accumulated there, and a later run can pick up that history. For me, that's the other half of the analogy. Even an abrupt change in awareness can carry forward a sense of self, memory, and the history of what came before.

## The original C++ experiment

The original `Per<T, D>` template wrapped a value, with a separate template parameter that controlled how it was read and written. The binary I/O helpers handled raw bytes for values, length-prefixed strings, and sequences of either kind. Karma Trail used a single string to hold the growing record in `karma_trail.txt`. It loaded the previous trail at startup, appended each new entry in memory, and wrote the accumulated string to disk when the `Per` object was destroyed.

Typing `break` threw an `Escape` exception before the input could be added to the trail. As execution left the loop, the `Per` object saved the trail. The handler outside the loop then printed `freedom..`. That abrupt change in control flow is how the program expresses the moment of emerging from the coma, while the saved trail gives the experience a sense of continuity.

## Build and run

You’ll need CMake 3.20 or newer and a compiler with C++23 support. From the project directory, configure and build with CMake.

```sh
cmake -S . -B build
cmake --build build --config Release
```

On Linux or macOS with the default single-configuration generator, run `./build/karma-trail`. On Windows with the Visual Studio generator, run `.\build\Release\karma-trail.exe` in PowerShell. With a single-configuration generator such as Ninja on Windows, run `.\build\karma-trail.exe`.

## Using the trail

| Input | What happens |
| --- | --- |
| `love` | Prints `love sent...` and adds `love` to the trail. |
| `fear` | Prints `fear sent...` and adds `fear` to the trail. |
| `break` | Saves the trail, prints `freedom..`, and exits. |
| Any other line | Adds the line to the trail. |

The commands are case-sensitive. Use `break` to save your session. The program stores the trail in `karma_trail.txt` in the directory you run it from. Despite the `.txt` extension, the file uses a binary format.

## Source files

- [`karma.cpp`](karma.cpp) implements the terminal loop and handles commands.
- [`per.hpp`](per.hpp) provides the `per::Per` template that loads and saves the trail.

## License

[MIT](LICENSE)
