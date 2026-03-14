# ---- Compiler and Flags ----
CC = gcc
CFLAGS = -Wall -Wextra -O2 `pkg-config --cflags gtk+-3.0`
LIBS = `pkg-config --libs gtk+-3.0` -lsqlite3

# ---- Object files (auto-detect all .c files) ----
SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)

# ---- Final Executable ----
TARGET = hospital.exe

# ---- Default rule ----
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

# ---- Clean rule ----
clean:
	rm -f $(OBJS) $(TARGET)
