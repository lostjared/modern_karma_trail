# Karma Trail

Karma Trail is a small C++ terminal experiment. It remembers what you type, shows the accumulated trail after each entry, and picks up where you left off the next time you run it. Type `break` to escape the loop.

## Build and run

You’ll need a C++23 compiler, such as `g++`. Run these commands from the project directory.

```sh
g++ -std=c++23 -pthread karma.cpp -o karma-trail
./karma-trail
```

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
