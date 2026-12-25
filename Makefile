CC      := clang
CFLAGS  := -std=c11
SAN     := -fsanitize=address,undefined

TARGET  := a.out
SRCS    := main.c allocator.c
OBJS    := $(SRCS:.c=.o)

.PHONY: all run debug clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c allocator.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

debug: CFLAGS += $(SAN)
debug: clean $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)