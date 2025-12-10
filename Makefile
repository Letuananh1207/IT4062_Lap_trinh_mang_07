# Tên file thực thi mặc định (chạy lệnh make)
TARGETS = server client

# Trình biên dịch C++
CXX = g++

# Các tùy chọn biên dịch
CXXFLAGS = -std=c++17 -Wall -g

# THƯ VIỆN CẦN THIẾT CHO SOCKET TRÊN WINDOWS
LDFLAGS = -lws2_32

# Danh sách các file nguồn
SOURCES = server.cpp client.cpp

# Danh sách các file đối tượng (.o)
OBJECTS = $(SOURCES:.cpp=.o)

# Luật chính: Biên dịch cả server và client
all: $(TARGETS)

server: server.o
	$(CXX) $(CXXFLAGS) server.o -o server $(LDFLAGS)

client: client.o
	$(CXX) $(CXXFLAGS) client.o -o client $(LDFLAGS)

# Luật tạo file đối tượng (.o) từ file nguồn (.cpp)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Luật dọn dẹp
clean:
	rm -f $(TARGETS) $(OBJECTS)