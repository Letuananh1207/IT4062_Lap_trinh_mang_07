CC = gcc
CFLAGS = -Wall -g

# Directories
SERVER_DIR = server
CLIENT_DIR = client
COMMON_DIR = common
MODEL_DIR = $(SERVER_DIR)/models
CONTROLLER_DIR = $(SERVER_DIR)/controllers
ROUTE_DIR = $(SERVER_DIR)/routes
CLIENT_CONTROLLER_DIR = $(CLIENT_DIR)/controllers
CLIENT_VIEW_DIR = $(CLIENT_DIR)/views

# Output binaries
SERVER_BIN = english_server
CLIENT_BIN = english_client

# Server source files
SERVER_SRCS = $(SERVER_DIR)/server.c \
              $(MODEL_DIR)/user_model.c \
              $(MODEL_DIR)/lesson_model.c \
              $(CONTROLLER_DIR)/auth_controller.c \
              $(CONTROLLER_DIR)/lesson_controller.c \
              $(ROUTE_DIR)/router.c

# Client source files
CLIENT_SRCS = $(CLIENT_DIR)/client.c \
              $(CLIENT_CONTROLLER_DIR)/client_controller.c \
              $(CLIENT_VIEW_DIR)/menu.c

# Object files
SERVER_OBJS = $(SERVER_SRCS:.c=.o)
CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)

# Default target
all: $(SERVER_BIN) $(CLIENT_BIN)

# Build server
$(SERVER_BIN): $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Server built successfully!"

# Build client
$(CLIENT_BIN): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Client built successfully!"

# Compile .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(SERVER_OBJS) $(CLIENT_OBJS) $(SERVER_BIN) $(CLIENT_BIN)
	rm -f myClient myClient.o a.out
	@echo "Cleaned build files"

# Run server
run-server: $(SERVER_BIN)
	./$(SERVER_BIN)

# Run client (requires server IP as argument)
run-client: $(CLIENT_BIN)
	./$(CLIENT_BIN) 127.0.0.1

# Help
help:
	@echo "Available targets:"
	@echo "  make all          - Build both server and client"
	@echo "  make server       - Build server only"
	@echo "  make client       - Build client only"
	@echo "  make clean        - Clean all build files"
	@echo "  make run-server   - Build and run server"
	@echo "  make run-client   - Build and run client"
	@echo "  make rebuild      - Clean and rebuild all"

# Rebuild everything
rebuild: clean all

.PHONY: all clean run-server run-client rebuild
