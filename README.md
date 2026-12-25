# Bit by Bit (ביט אחר ביט)

> **🚧 Work in progress.** The embedded and C++ interview tracks are ready. The operating-systems track has its first lesson.

An interactive learning app, in Hebrew, built with Claude, that helps CS graduates get hands-on practice in the topics they need to strengthen, learning as they code. Each lesson explains one topic in short steps with self-check questions, then asks you to complete real code. The app compiles your code with GCC, tests it, and shows the result, on a virtual board where it fits. No hardware is needed.

![A lesson: explanation, code editor, virtual board and test results](docs/lesson.png)

## Features

- **Real C and C++, real compiler.** Your code is compiled with GCC or g++ and checked with [Unity](https://github.com/ThrowTheSwitch/Unity) unit tests, against simulated registers where needed.
- **Self-check questions** inside the lessons: pick an answer and get an explanation right away.
- **Virtual board and signal graphs.** Step through what your code did and watch the register bits, LEDs and signals change.
- **Clear feedback.** Failed tests show the expected and actual values. Compiler errors, endless loops and crashes each get their own explanation.
- **Hints and solutions.** Three hints per lesson, from a nudge to almost the answer. Opening the solution marks the lesson to try again later.
- **Saved progress.** Your code and progress are kept on your computer, and you continue where you stopped.
- **Nine color themes,** dark and light.

![Home screen](docs/home.png)

## Tracks

**Embedded development in C** (8 lessons, ready)

| # | Topic |
|---|---|
| 1 | Bit operations |
| 2 | Driving an LED through GPIO registers |
| 3 | Reading a button, with debounce |
| 4 | Timers and PWM |
| 5 | Interrupts |
| 6 | UART with a ring buffer |
| 7 | I2C temperature sensor |
| 8 | Task scheduler |

**Operating systems, from an RTOS point of view** (1 of 8 lessons ready)

| # | Topic | Status |
|---|---|---|
| 1 | Tasks and context switch | Ready |
| 2–8 | Round-robin scheduling, priorities, mutex, priority inversion, semaphores, deadlock, memory pools | Planned |

**C++ interview questions** (14 questions, ready)

- **What does it print?** Object slicing, construction order, virtual calls in constructors, `static` and references, signed and unsigned.
- **Find the bug.** A missing virtual destructor, `erase` in a loop, a dangling reference, midpoint overflow, a reverse loop with `size_t`.
- **Implement it.** Reverse a linked list, balanced brackets, your own `UniquePtr`, cycle detection.

## Run it

You need the [.NET 8 SDK](https://dotnet.microsoft.com/download/dotnet/8.0) and GCC with g++ on your `PATH`. On Windows, you can instead extract [w64devkit](https://github.com/skeeto/w64devkit) to `tools/w64devkit`. So far the app has only been tested on Windows.

```
git clone https://github.com/Shaysaraf12/EmbeddedTrainer.git
cd EmbeddedTrainer
dotnet run
```

Then open http://localhost:5071.

> **Run it only on your own computer.** The app runs the code you type without a sandbox, so it accepts connections from localhost only. Do not host it publicly as it is.

## How it works

1. The C# server copies your code and the lesson's tests to a temporary folder and compiles them with GCC or g++.
2. It runs the program with a time limit and reads the test results from its output.
3. The program also reports the register value after each step, and the board plays those steps back.

Each track is a folder under [`Lessons`](Lessons), and each lesson is a folder inside it with its explanation, starter code, tests, hints and solution.

**Built with** C#, ASP.NET Core, Blazor, C, C++, GCC, Unity, Monaco Editor, with [Claude](https://claude.com).
