CC = clang
CFLAGS = -Wall -Wextra -std=c11
TARGET = keylite

SOURCES = src/main.c src/database.c

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean