# Makefile for English Learning Server Backend

# Compiler
CXX = g++

# MySQL paths (adjust these to match your installation)
MYSQL_INCLUDE = -I"C:/Program Files/MySQL/MySQL Server 8.3/include"
MYSQL_LIB = -L"C:/Program Files/MySQL/MySQL Server 8.3/lib"

# Compiler flags
CXXFLAGS = -std=c++11 -Wall -g $(MYSQL_INCLUDE)

# Linker flags
LDFLAGS = -lws2_32 -lmysql $(MYSQL_LIB)

# Targets
TARGETS = server client server_backend

# Original sources
SERVER_SRC = server.cpp
CLIENT_SRC = client.cpp

# Backend sources
BACKEND_SRCS = server_backend.cpp DatabaseManager.cpp CommandHandler.cpp Logger.cpp
BACKEND_OBJS = $(BACKEND_SRCS:.cpp=.o)

# Default target
all: $(TARGETS)

# Original server (without database)
server: server.o
	$(CXX) $(CXXFLAGS) server.o -o server -lws2_32

# Client
client: client.o
	$(CXX) $(CXXFLAGS) client.o -o client -lws2_32

# Backend server (with database)
server_backend: $(BACKEND_OBJS)
	$(CXX) -o server_backend $(BACKEND_OBJS) $(LDFLAGS)
	@echo "Backend server built successfully!"
	@echo "Run with: ./server_backend"

# Compile object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Dependencies
server_backend.o: server_backend.cpp DatabaseManager.h CommandHandler.h Logger.h ConfigReader.h
DatabaseManager.o: DatabaseManager.cpp DatabaseManager.h
CommandHandler.o: CommandHandler.cpp CommandHandler.h DatabaseManager.h
Logger.o: Logger.cpp Logger.h

# Clean
clean:
	rm -f $(TARGETS) *.o *.exe

# Clean and rebuild
rebuild: clean all

# Run backend server
run: server_backend
	./server_backend

# Help
help:
	@echo "Makefile for English Learning System"
	@echo ""
	@echo "Targets:"
	@echo "  all              - Build all targets (default)"
	@echo "  server           - Build original server (no database)"
	@echo "  client           - Build client"
	@echo "  server_backend   - Build backend server with MySQL"
	@echo "  clean            - Remove build files"
	@echo "  rebuild          - Clean and build all"
	@echo "  run              - Build and run backend server"
	@echo "  help             - Show this help"
	@echo ""
	@echo "Note: Adjust MySQL paths in Makefile if needed"

.PHONY: all clean rebuild run help