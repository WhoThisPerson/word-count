CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11

TARGET = main

ifdef DEBUG
CFLAGS += -g -O0 -DDEBUG -DCOLOR -DERROR -DSUCCESS -DWARN -DINFO
endif

# OS detection
ifeq ($(OS),Windows_NT)
    RM = del /Q
    EXE = .exe
else
    RM = rm -f
    EXE =
endif

$(TARGET)$(EXE): main.c
	$(CC) $(CFLAGS) -o $@ $<

.PHONY: clean debug
clean:
	$(RM) $(TARGET)$(EXE)

debug:
	$(MAKE) DEBUG=1   