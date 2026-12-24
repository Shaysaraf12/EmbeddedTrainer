# Bit by Bit (ביט אחר ביט)

> **🚧 Work in progress.** All eight lessons of the embedded track are ready. An operating-systems track is planned next.

An interactive app, in Hebrew, for learning embedded development in C. Each lesson explains one topic, then asks you to complete real C code. The app compiles your code with GCC, tests it, and shows the result on a virtual board. No hardware is needed.

![A lesson: explanation, code editor, virtual board and test results](docs/lesson.png)

## Features

- **Real C, real compiler.** Your code is compiled with GCC and checked with [Unity](https://github.com/ThrowTheSwitch/Unity) unit tests, against simulated registers.
- **Virtual board.** Step through what your code did and watch the register bits and LEDs change.
- **Clear feedback.** Failed tests show the expected and actual values. Compiler errors, endless loops and crashes each get their own explanation.
- **Hints and solutions.** Three hints per lesson, from a nudge to almost the answer. Opening the solution marks the lesson to try again later.
- **Saved progress.** Your code and progress are kept on your computer, and you continue where you stopped.
- **Nine color themes,** dark and light.

![Home screen](docs/home.png)

## Lessons

| # | Topic | Status |
|---|---|---|
| 1 | Bit operations | Ready |
| 2 | Driving an LED through GPIO registers | Ready |
| 3 | Reading a button, with debounce | Ready |
| 4 | Timers and PWM | Ready |
| 5 | Interrupts | Ready |
| 6 | UART with a ring buffer | Ready |
| 7 | I2C temperature sensor | Ready |
| 8 | Task scheduler | Ready |

## Run it

You need the [.NET 8 SDK](https://dotnet.microsoft.com/download/dotnet/8.0) and GCC on your `PATH`. On Windows, you can instead extract [w64devkit](https://github.com/skeeto/w64devkit) to `tools/w64devkit`. So far the app has only been tested on Windows.

```
git clone https://github.com/Shaysaraf12/EmbeddedTrainer.git
cd EmbeddedTrainer
dotnet run
```

Then open http://localhost:5071.

> **Run it only on your own computer.** The app runs the C code you type without a sandbox, so it accepts connections from localhost only. Do not host it publicly as it is.

## How it works

1. The C# server copies your code and the lesson's tests to a temporary folder and compiles them with GCC.
2. It runs the program with a time limit and reads the test results from its output.
3. The program also reports the register value after each step, and the board plays those steps back.

Each lesson is a folder under [`Lessons`](Lessons) with its explanation, starter code, tests, hints and solution.

**Built with** C#, ASP.NET Core, Blazor, C, GCC, Unity, Monaco Editor.
