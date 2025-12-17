# Project
NAME    := 2048
SRC     := main.c
CC      := gcc

# Detect OS
UNAME_S := $(shell uname -s)

# Flags
CFLAGS  := -std=c11 -Wall -Wextra -O2

# macOS-specific settings
ifeq ($(UNAME_S),Darwin)
    CFLAGS  += $(shell pkg-config --cflags raylib 2>/dev/null || echo "-I/opt/homebrew/include -I/usr/local/include")
    LDFLAGS := $(shell pkg-config --libs raylib 2>/dev/null || echo "-L/opt/homebrew/lib -L/usr/local/lib -lraylib")
    LDFLAGS += -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL
else
    # Linux/other settings
    CFLAGS  += $(shell pkg-config --cflags raylib)
    LDFLAGS := $(shell pkg-config --libs raylib)
endif

# Targets
all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(NAME) $(NAME).wasm $(NAME).js $(NAME).html $(NAME).data

run: $(NAME)
	./$(NAME)

# WebAssembly target
web: $(NAME).html
	@echo "WebAssembly build complete!"
	@echo "Run 'make serve' to start a local web server"

$(NAME).html: $(SRC)
	emcc $(SRC) -o $(NAME).html \
		-std=c11 -Wall -Wextra -O2 \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s TOTAL_MEMORY=67108864 \
		-s FORCE_FILESYSTEM=1 \
		--preload-file resources \
		--shell-file shell.html \
		-DPLATFORM_WEB \
		$(shell pkg-config --cflags raylib 2>/dev/null || echo "") \
		$(shell pkg-config --libs raylib 2>/dev/null || echo "-lraylib")

# Simple HTTP server for testing
serve:
	@echo "Starting web server at http://localhost:8000"
	@echo "Open http://localhost:8000/$(NAME).html in your browser"
	@echo "Press Ctrl+C to stop the server"
	@python3 -m http.server 8000

.PHONY: all clean run web serve
