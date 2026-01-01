# =========================
# Detect OS
# =========================
ifeq ($(OS),Windows_NT)
    PLATFORM := WINDOWS
else
    PLATFORM := LINUX
endif

# =========================
# Directories
# =========================
SRC_DIR := src
# Đặt INC_DIR là src để có thể include "database/xxx.h" chính xác
INC_DIR := src
OBJ_DIR := build/obj
BIN_DIR := bin
LIB_DIR := lib

# =========================
# Compiler
# =========================
CXX := g++

# =========================
# MySQL paths
# =========================
ifeq ($(PLATFORM),WINDOWS)
    MYSQL_INC := C:/Program\ Files/MySQL/MySQL\ Server\ 9.5/include
    MYSQL_LIB := C:/Program\ Files/MySQL/MySQL\ Server\ 9.5/lib
else
    MYSQL_INC := /usr/include/mysql
    MYSQL_LIB := /usr/lib
endif

# =========================
# Flags
# =========================
# -I$(INC_DIR) giúp tìm kiếm các file header trong src/
CXXFLAGS := -std=c++11 -Wall -g -I$(INC_DIR) -I$(MYSQL_INC)

ifeq ($(PLATFORM),WINDOWS)
    SYS_LIBS := -lws2_32
    MYSQL_LINK := -lmysql
    EXE := .exe
else
    SYS_LIBS :=
    MYSQL_LINK := -lmysqlclient
    EXE :=
endif

LDFLAGS := $(SYS_LIBS) $(MYSQL_LINK) -L$(MYSQL_LIB)

# =========================
# Sources
# =========================
# Thêm lesson_dal.cpp vào danh sách DAL_SRC
DAL_SRC := \
    $(SRC_DIR)/database/db_manager.cpp \
    $(SRC_DIR)/database/user_dal.cpp \
    $(SRC_DIR)/database/lesson_dal.cpp \
    $(SRC_DIR)/database/test_dal.cpp \
    $(SRC_DIR)/database/chat_dal.cpp \
    $(SRC_DIR)/database/exercise_dal.cpp \
    $(SRC_DIR)/database/progress_dal.cpp \
    $(SRC_DIR)/database/game_dal.cpp

SERVER_SRC := $(SRC_DIR)/server.cpp $(DAL_SRC)
CLIENT_SRC := $(SRC_DIR)/client.cpp

# =========================
# Objects
# =========================
SERVER_OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SERVER_SRC))
CLIENT_OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CLIENT_SRC))

# =========================
# Binaries
# =========================
SERVER_BIN  := $(BIN_DIR)/server$(EXE)
CLIENT_BIN  := $(BIN_DIR)/client$(EXE)

# =========================
# Default targets
# =========================
all: dirs $(SERVER_BIN) $(CLIENT_BIN)

# =========================
# Create directories
# =========================
dirs:
	@mkdir -p $(OBJ_DIR) $(OBJ_DIR)/database $(BIN_DIR)

# =========================
# Compile logic
# =========================
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# =========================
# Link logic
# =========================
$(SERVER_BIN): $(SERVER_OBJS)
	$(CXX) $^ -o $@ $(LDFLAGS)

$(CLIENT_BIN): $(CLIENT_OBJS)
	$(CXX) $^ -o $@ $(SYS_LIBS)

# =========================
# Run commands
# =========================
run_server: $(SERVER_BIN)
	./$(SERVER_BIN)

run_client: $(CLIENT_BIN)
	./$(CLIENT_BIN)

# =========================
# Clean
# =========================
clean:
	rm -rf build bin

.PHONY: all clean run_server run_client dirs