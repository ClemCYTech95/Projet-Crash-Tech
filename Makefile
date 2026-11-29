CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=c11
TARGET := crashTech.exe
OBJECTS := crashTech.o yearData.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

%.o: %.c yearData.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJECTS) $(TARGET)
