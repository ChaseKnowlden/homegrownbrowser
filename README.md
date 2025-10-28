# HomegrownBrowser

A simple web browser written in C++ from scratch for educational purposes.

## Features (Planned)

- **Basic Navigation**: URL input, back/forward buttons, reload
- **HTML Rendering Engine**: Parse and render HTML content
- **CSS Support**: Parse and apply CSS styles
- **Network Manager**: HTTP/HTTPS requests
- **DOM Tree**: Document Object Model representation
- **Layout Engine**: Calculate element positions and sizes
- **Caching**: Basic page caching for improved performance

## Project Structure

```
homegrownbrowser/
├── main.cpp                      # Entry point
├── browser/
│   ├── browser_window.h/cpp      # Main browser window
│   ├── rendering_engine.h/cpp    # HTML/CSS rendering
│   └── network_manager.h/cpp     # Network requests
├── CMakeLists.txt                # CMake build configuration
├── Makefile                      # Simple Make build
└── README.md                     # This file
```

## Prerequisites

You need Qt6 installed on your system:

**macOS (using Homebrew):**

```bash
brew install qt6
```

**Linux (Ubuntu/Debian):**

```bash
sudo apt-get install qt6-base-dev qt6-base-dev-tools
```

## Building

### Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
make
```

### Using Make

```bash
make
```

## Running

```bash
./homegrownbrowser
```

The browser will open with a graphical window. Enter URLs in the address bar and click "Go" or press Enter.

## TODO

- [ ] Implement actual HTTP client (using libcurl or similar)
- [ ] Add HTML parser (custom or use libraries like gumbo)
- [ ] Implement CSS parser
- [ ] Create DOM tree structure
- [ ] Build layout engine (box model)
- [x] Add Qt6 GUI framework
- [ ] Implement JavaScript engine integration
- [ ] Add bookmark management
- [ ] History tracking
- [ ] Tab support
- [ ] SSL/TLS support
- [ ] Cookie management
- [ ] Form handling

## Dependencies

- **Qt6**: GUI framework (Widgets, Network)
- **libcurl** (future): More robust HTTP/HTTPS requests
- **OpenSSL** (future): SSL/TLS support
- HTML/CSS parsing libraries (future, optional)

## License

MIT License - Feel free to use this for learning purposes.
