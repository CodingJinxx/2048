# 2048 Game

A native implementation of the classic 2048 puzzle game built with C and Raylib. Play it natively on your desktop or in your web browser via WebAssembly!

## Dependencies

### macOS

Install dependencies using [Homebrew](https://brew.sh/):

```bash
# Install Raylib
brew install raylib

# For WebAssembly compilation (optional)
brew install emscripten
```

### Arch Linux

Install dependencies using pacman:

```bash
# Install Raylib
sudo pacman -S raylib

# For WebAssembly compilation (optional)
sudo pacman -S emscripten
```

## Building and Running

### Native Build

Compile and run the native version:

```bash
# Compile the game
make

# Run the game
make run

# Or compile and run in one step
make && make run
```

### WebAssembly Build

Compile for the web and run in a browser:

```bash
# Compile to WebAssembly
make web

# Start a local web server
make serve
```

Then open your browser to `http://localhost:8000/2048.html`

### Clean Build Files

Remove all compiled files:

```bash
make clean
```

## GitHub Pages Deployment

This project includes a GitHub Actions workflow that automatically builds and deploys the game to GitHub Pages.

### Setup Instructions

1. **Push your code to GitHub**:
   ```bash
   git init
   git add .
   git commit -m "Initial commit"
   git branch -M main
   git remote add origin https://github.com/YOUR_USERNAME/2048.git
   git push -u origin main
   ```

2. **Enable GitHub Pages**:
   - Go to your repository on GitHub
   - Navigate to **Settings** > **Pages**
   - Under "Build and deployment", select **Source**: "GitHub Actions"
   - Save the settings

3. **Automatic Deployment**:
   - Every push to the `main` or `master` branch will trigger a new deployment
   - The workflow will compile the WebAssembly version and publish it
   - Your game will be available at: `https://YOUR_USERNAME.github.io/2048/`

4. **Manual Deployment**:
   - Go to **Actions** tab in your repository
   - Select "Deploy to GitHub Pages" workflow
   - Click "Run workflow" to manually trigger a deployment

## Make Targets

| Target | Description |
|--------|-------------|
| `make` or `make all` | Compile the native executable |
| `make run` | Run the native executable |
| `make web` | Compile to WebAssembly (creates HTML/JS/WASM files) |
| `make serve` | Start a local web server on port 8000 for the WebAssembly build |
| `make clean` | Remove all compiled files (native and web builds) |

## How to Play

- Use **arrow keys** to move the tiles
- When two tiles with the same number touch, they merge into one
- Join the numbers and get to the **2048 tile** to win!
- Continue playing to reach even higher scores

## Project Structure

```
2048/
├── main.c          # Main game source code
├── Makefile        # Build configuration
├── shell.html      # HTML template for WebAssembly build
├── resources/      # Game resources
│   └── ClearSans.ttf  # Font file
└── README.md       # This file
```

## Requirements

- **C Compiler**: GCC or Clang
- **Raylib**: Graphics library (version 4.0 or higher recommended)
- **Emscripten**: For WebAssembly compilation (optional)
- **Python 3**: For the local web server (built-in on macOS/Linux)

## Troubleshooting

### macOS: "raylib not found"

If you installed raylib with Homebrew but get a "not found" error:

```bash
# For Apple Silicon Macs
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"

# For Intel Macs
export PKG_CONFIG_PATH="/usr/local/lib/pkgconfig:$PKG_CONFIG_PATH"
```

## License

This is a personal project implementation of the 2048 game concept.

## Credits

- Original 2048 game by Gabriele Cirulli
- Built with [Raylib](https://www.raylib.com/)
- Clear Sans font by Intel
