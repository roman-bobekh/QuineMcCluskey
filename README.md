# QuineMcCluskey

C++ implementation of the Quine-McCluskey Boolean minimization algorithm, applied to compile a minimax Tic-Tac-Toe solver into two minimized Boolean expressions (`evaluateDraw` and `evaluateWin`).

## Run

Open `QuineMcCluskey.sln` in Visual Studio and build (or compile `src/main.cpp`, `src/Board.cpp`, and `src/Engine.cpp` with C++17).

Set `training = false` in `src/main.cpp` to play directly using the pre-minimized functions without re-running minimization.
