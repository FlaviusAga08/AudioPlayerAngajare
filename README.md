# AudioPlayerAngajare

A desktop audio player built with Qt6, featuring full playback controls, a customizable UI, and a system-wide global hotkey.

---

## Features

- **Playback controls** — Play, Pause, Stop, seek forward/backward by 5 seconds
- **Timeline scrubbing** — Drag the position slider to jump anywhere in the track
- **Volume control** — Slider (0–100) with mute/unmute toggle, default 70%
- **File support** — Open `.mp3` and `.wav` files via file dialog
- **Time display** — Real-time current/total time shown as `MM:SS` or `HH:MM:SS`
- **Global hotkey** — `Ctrl+Alt+P` plays/pauses from anywhere on the desktop (X11)
- **Dark themed UI** — Purple/orange color scheme with styled rounded buttons

---

## Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++17 |
| GUI framework | Qt6 (Core, Widgets) |
| Audio backend | Qt6 Multimedia (`QMediaPlayer`, `QAudioOutput`) |
| Global hotkey | X11 / XCB native event filtering |
| Build system | QMake |
| Platform | Linux (X11/XCB) |

---

## Prerequisites

- Qt6 with the `multimedia` module
- X11 development libraries (`libx11-dev`)
- XCB development libraries
- A C++17-capable compiler (GCC or Clang)

On Debian/Ubuntu:

```bash
sudo apt install qt6-base-dev qt6-multimedia-dev libx11-dev libxcb1-dev
```

---

## Build & Run

```bash
qmake AudioPlayerAngajare.pro
make
./AudioPlayerAngajare
```

---

## Project Structure

```
AudioPlayerAngajare/
├── main.cpp              # Entry point; initializes QApplication and MainWindow
├── mainwindow.h          # Main window class declaration
├── mainwindow.cpp        # Playback logic, UI event handling, time formatting
├── mainwindow.ui         # Qt Designer UI layout (buttons, sliders, labels)
├── hotkeyfilter.h        # Global hotkey class declaration
├── hotkeyfilter.cpp      # X11 hotkey registration and native event processing
└── AudioPlayerAngajare.pro  # QMake project file
```

---

## Global Hotkey

The hotkey `Ctrl+Alt+P` is registered system-wide on startup using X11's `XGrabKey`. It works regardless of which window is focused and correctly handles modifier combinations involving CapsLock and NumLock. If another application has already grabbed the same combination, the player logs a warning and continues without it.

---

## Architecture

The application follows a straightforward event-driven model:

- **MainWindow** — combines the view (`.ui` file) and controller (playback slots)
- **HotKeyFilter** — `QAbstractNativeEventFilter` subclass for low-level X11 key events
- **QMediaPlayer / QAudioOutput** — Qt's built-in audio engine for decoding and output

Signal/slot connections wire UI interactions to media player calls, and media player state changes back to UI updates (position, duration, mute state).

