<div align="center">

# MyGKrellm
### Epitech — Daily Exercises | Year 2

![Language](https://img.shields.io/badge/language-C%2B%2B-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2025-lightgrey?style=for-the-badge)
![Status](https://img.shields.io/badge/status-validated-brightgreen?style=for-the-badge)

</div>

A system monitor in C++ inspired by GKrellm — displays live CPU, RAM, network, temperature, battery, sound, and datetime info. Two rendering backends: ncurses for the terminal and SFML for a graphical window, switchable at launch with `--sfml`.

## How it works

```
src/
  main.cpp                    arg parsing, display selection, Core::run()
  Core.cpp                    module registry, refresh loop (100ms), display dispatch
  modules/
    AModule.cpp               base class with update() and getData() interface
    CPUModule.cpp             reads /proc/stat for per-core usage
    RAMModule.cpp             reads /proc/meminfo for used/total/free
    NetworkModule.cpp         reads /proc/net/dev for rx/tx bytes
    TemperatureModule.cpp     reads /sys/class/thermal for CPU temp
    BatteryModule.cpp         reads /sys/class/power_supply for charge %
    SoundModule.cpp           ALSA volume query
    DateTimeModule.cpp        system clock, formatted datetime string
    SystemInfo.cpp            hostname, OS, uptime
  displays/
    NCursesDisplay.cpp        ncurses panels layout, color pairs, axis/line graphs
    SFMLDisplay.cpp           SFML window with graphs and text
    AGraphics.cpp             shared graph base
    ncurses/                  ColorManager, WindowManager, AxisGraph, LineGraph
    sfml/                     SFMLAxisGraph, SFMLLineGraph
  utils/
    CPUUtils.cpp              /proc/stat parsing helpers
include/
  Core.hpp                    module map + display interface
  IModule.hpp                 update() / getData() pure virtual
  IDisplay.hpp                init() / draw() / handleEvents() pure virtual
  AModule.hpp                 ...
```

`Core` owns a `std::map<std::string, std::shared_ptr<IModule>>` and calls `update()` on each module every tick, then passes the results to the active display via `draw(getActiveModules())`. The 100ms refresh loop sleeps for the remainder of each tick to stay consistent.

Modules and display are completely decoupled: the display only ever sees the `IModule` interface, so adding a new sensor or a third rendering backend doesn't require touching anything else.

## Build & Run

```bash
make
./MyGKrellm          # ncurses terminal display
./MyGKrellm --sfml   # SFML graphical window
```

Requires libsfml, libncurses, and libpanel.

## A few things worth noting

The `--sfml` flag is the only argument. The display selection happens before `Core::init()`, so the core never needs to know which backend is active — it just calls the `IDisplay` interface.

Both ncurses and SFML backends implement their own graph widgets (`AxisGraph`, `LineGraph`) separately. The ncurses versions use ncurses panels and color pairs; the SFML versions draw `sf::RectangleShape` arrays. `AGraphics` holds the shared logic but both stacks are mostly independent, which kept the rendering code clean.

`CPUModule` reads `/proc/stat` twice per tick to compute a delta and get actual usage percentage rather than a point-in-time snapshot. `NetworkModule` does the same with rx/tx byte counters.

---

Built as part of my Epitech curriculum (Promo 2028).
Group project (PDGRUSH3 — william.jolivet).
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
