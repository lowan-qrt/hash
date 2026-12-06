# Hash

**Version 0.4.0**

A minimal Markdown editor written in C with [IUP](https://github.com/gen2brain/iup-go),
for macOS and Linux.

## Features

- Open, edit and save Markdown files (`.md`)
- Live preview next to the editor, updated as you type: titles, bold, italic,
  strikethrough, inline code, code blocks, bulleted, numbered and task lists,
  quotes, links, horizontal rules and tables
- `File` menu: `New`, `Open`, `Save`, `Save as...`, `Settings...`, `Quit`
- `Edit` menu: `Cut`, `Copy`, `Paste`, `Select All`
- `Format` menu and toolbar: bold, italic, strikethrough and code, which
  surround the selected text with the matching Markdown symbols
- Keyboard shortcuts, shown in the menus: `Cmd+N`, `Cmd+O`, `Cmd+S`,
  `Cmd+Shift+S`, `Cmd+X`, `Cmd+C`, `Cmd+V`, `Cmd+A`, `Cmd+B` and `Cmd+I` on
  macOS (`Ctrl` instead of `Cmd` on Linux)
- Window title showing the opened file, with a `*` when it differs from the
  saved version (undoing your changes removes it)
- Asks before discarding unsaved changes
- Dark grey theme, with colors defined in `src/theme/theme.h`
- Interface in English or French, following the system language (`LANG`
  variable). The `Window` and `Help` menus added by IUP stay in English.
- Settings window (`File` menu) to choose the language, saved between launches;
  the application can restart to apply it
  The choice is stored in `~/Library/Application Support/hash/config` on macOS
  (delete this file to go back to the language of the system)
- Native menus, windows and file dialogs

The live preview and the formatting toolbar have only been tested on macOS.

### Known limits of the preview

The preview is rendered by IUP, so a few elements are not displayed perfectly:

- quotes have no vertical bar
- the rows of a table are merged into a single row
- the background of a code block follows each line instead of forming a block

## Requirements

| Tool | Purpose |
|---|---|
| `make`, `gcc` | compile |
| `cmake` 3.20 or later | build IUP |
| `pkg-config` | provide IUP's compiler options |
| `curl`, `tar`, `shasum` | download and verify IUP |
| GTK3 (Linux only) | display |

### macOS

```
xcode-select --install
brew install cmake pkg-config
```

`curl`, `tar` and `shasum` ship with macOS.

### Linux (Debian / Ubuntu)

```
sudo apt install build-essential cmake pkg-config curl libgtk-3-dev
```

## Build and run

From the project folder (its path must not contain spaces):

```
make deps     # only once
make build
make run
```

To only build the application without keeping the dependencies:

```
make release
make run
```

| Command | What it does |
|---|---|
| `make deps` | downloads IUP 4.0.0, verifies the archive, builds it and installs it into `deps/` |
| `make build` (or `make`) | compiles the application |
| `make release` | `deps` + `build`, then removes `deps/`: for using the app, not for developing it |
| `make run` | runs the application, **without recompiling** |
| `make build run` | compiles, then runs |
| `make clean` | removes the compiled application |
| `make purge` | `clean`, then also removes `deps/` |

## Options

Use a `cmake` that is not in your `PATH`:

```
make deps CMAKE=/path/to/cmake
```

Use an IUP already installed elsewhere:

```
make build IUP_DIR=/path/to/iup
```

## License

[MIT](LICENSE)
