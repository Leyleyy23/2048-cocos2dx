# 2048-cocos2dx


**Platform note:** This project was developed, built and tested on
**Ubuntu 24.04 (64-bit)**. The submitted executable is a Linux program and does not run on Windows.


A 2048 game written in C++ with Cocos2d-x 4.0. It has a classic mode with
random tiles and a challenge mode with fixed boards, a target tile and a move
limit. An unfinished classic game is saved automatically, and the best 10
scores are kept in a local leaderboard.

## Author

Lea Čurin (student ID 2659090), solo project (group 14)

Note: the commits by `leacu` and `Leyleyy23` are both mine. The setup commit
was made with my home university email, which is linked to a different GitHub account.


## Environment

- Ubuntu 24.04
- GCC 13, CMake 3.28, Python 3
- Cocos2d-x 4.0 (not included in this repository because of its size)

## Build

1. Install the dependencies:

```bash
sudo apt-get install build-essential cmake git unzip python-is-python3 \
  libx11-dev libxmu-dev libglu1-mesa-dev libgl2ps-dev libxi-dev libzip-dev \
  libpng-dev libcurl4-gnutls-dev libfontconfig1-dev libsqlite3-dev \
  libglew-dev libssl-dev libgtk-3-dev libglfw3-dev xorg-dev
```

2. Download Cocos2d-x 4.0 from https://cocos.com/en/cocos2dx-download, unzip it
   and link it into the project folder as `cocos2d`:

```bash
ln -s /path/to/cocos2d-x-4.0 cocos2d
```

3. Build:

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug -DPYTHON_COMMAND=/usr/bin/python3 \
  -DCMAKE_CXX_FLAGS="-include cstdint -include memory -include limits -include functional -include algorithm"
make -j8
```

The extra `-include` flags are needed because Cocos2d-x 4.0 is older than GCC 13
and relies on headers that are no longer included automatically.
`proj.linux/glibc_compat.cpp` adds math functions that the prebuilt Cocos2d-x
libraries need but newer Ubuntu versions no longer provide.

## Run

The submitted executable needs the packages from step 1 of the build section.

```bash
cd bin/Game2048
./Game2048
```

## Controls

| Key | Action |
|---|---|
| Arrow keys | Move the tiles |
| R | Restart the game or level |
| M | Back to the menu |
| U | Undo the last move |
| Mouse | Click the menu buttons |


## Tests

The game logic does not depend on Cocos2d-x, so the tests run without it.
From the project folder:

```bash
g++ -std=c++11 Tests/board_test.cpp Classes/model/Board.cpp -o board_test && ./board_test
g++ -std=c++11 Tests/challenge_test.cpp Classes/model/*.cpp -o challenge_test && ./challenge_test
```

Both programs should end with `0 test(s) failed`.
