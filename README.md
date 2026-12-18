# Linkup: CS214 Social Networking App

A terminal social network in C++. Users register, add friends, post, read a news feed,
message friends and search for people. Every data structure is written by hand: no STL
containers (`std::string` is the only library type we store data in).

## Build and run (Windows, MinGW g++)

Double-click `build.bat`, or in PowerShell:

```powershell
.\build.bat
```

```powershell
.\linkup.exe
```

To build by hand:

```powershell
g++ -std=c++17 -O2 -static -o linkup.exe main.cpp src\App.cpp src\BST.cpp src\Graph.cpp src\HashMap.cpp src\PostList.cpp src\SocialNetwork.cpp src\Storage.cpp src\Utils.cpp
```

On Linux or macOS, drop `-static` and `.exe`: `g++ -std=c++17 -O2 -o linkup main.cpp src/*.cpp`.

**Why `-static`:** on a PC where Git for Windows is also installed, a different
`libstdc++-6.dll` can come first on PATH. The program then loads the wrong C++ runtime and
crashes at startup. Linking statically puts the runtime inside the .exe, so it always works,
including on a lab PC with no compiler.

## Accounts

| Who | Username | Password |
|---|---|---|
| Admin (fixed account) | `admin` | `admin123` |
| Demo users | `ali`, `mohid`, `sara`, `ahmed`, `fatima`, `bilal`, `ayesha`, `usman`, `hina`, `zain`, `omar`, `maryam` | `pass123` |

**To reset the demo data,** delete the `data` folder. The next run rebuilds it with fresh
timestamps.

**Optional data folder:** `linkup.exe myfolder` uses `myfolder` instead of `data`.

## Demo script for the viva (about 5 minutes)

1. Log in as `ali`. The welcome line shows unread messages and pending requests (F7 Req 3).
2. **2 Friend requests inbox:** accept Hina's (the oldest, at the front of the queue) and decline Bilal's (F2).
3. **3 My friends (A-Z):** shows the result of the insertion sort (F2 Req 5).
4. **6 Friend suggestions:** Fatima comes first with 2 mutual friends, then Ahmed and Zain with 1 each (F3).
5. **7 Degrees of separation:** `ali` to `usman` takes 5 hops, found by BFS. `ali` to `maryam` is not connected (F3).
6. **10 New post**, then **11 My posts:** walk with `n`/`p`, delete with `d`. Then **12 Undo** brings it back (F4).
7. **13 News feed:** move with `n`/`p`. Use `j` with a date a week ago to jump there by binary search (F5).
8. **8 Search** and **9 List all users** use the BST (F6). **15 Inbox:** read the messages oldest first (F7).
9. Log out. Log in as `admin`. **5 Friend groups** shows the DFS groups. **3 Delete** `zain`, then **5** again: the group splits (F8).
10. Open `data\posts.txt` to show the file format.

## Automatic feature tour

In VS Code: **Terminal → Run Task → Demo: tour of all features**. Or in PowerShell:

```powershell
powershell -ExecutionPolicy Bypass -File demo\run_demo.ps1
```

This feeds the answers in `demo\demo_inputs.txt` into the app and prints a captioned
transcript of every feature (F1-F8). It uses fresh demo data in a temporary folder, so your
`data` folder is not changed. In that file, lines starting with `#` are captions.

## Benchmark

```powershell
.\benchmark.exe
```

This times BFS, DFS, merge sort, insertion sort, binary search, the hash map and the BST on
generated networks of 300, 1,000, 3,000 and 10,000 users, as the proposal promises.

## Project layout

```
main.cpp              entry point: load data, run menus, save on exit
benchmark.cpp         timing experiment on generated data
build.bat             build script
data/                 users, friends, requests, posts and messages (.txt, '|' separated)
src/
  DynamicArray.h      growable array (feed, ID table, temp lists)
  Stack.h             array stack (undo deleted posts)
  LinkedQueue.h       linked-list queue (friend requests)
  ArrayQueue.h        circular array queue (message inbox, BFS queue)
  HashMap.h/.cpp      chained hash map, username -> ID (login, registration)
  BST.h/.cpp          binary search tree of usernames (search, A-Z list)
  Graph.h/.cpp        adjacency-list graph + BFS + DFS + friends-of-friends
  PostList.h/.cpp     doubly linked list of a user's posts
  Sorting.h           insertion sort, merge sort, binary search
  Models.h            Post, Message
  User.h              one account and its per-user structures
  SocialNetwork.h/.cpp  all feature logic F1-F8
  Storage.cpp         file loading, saving, demo data
  App.h/.cpp          text menus
  Utils.h/.cpp        password hash, time parsing, input helpers
```

See `VIVA_NOTES.md` for the explanation of every structure, the complexity table, and
likely viva questions.
