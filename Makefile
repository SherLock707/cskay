# csky — Makefile
# Targets: all, clean, install, uninstall

CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -O2 -Isrc
LDFLAGS = -lncursesw

TARGET  = csky
SRCDIR  = src
SRCS    = $(SRCDIR)/main.c $(SRCDIR)/star.c $(SRCDIR)/shooting_star.c
OBJS    = $(SRCS:.c=.o)

PREFIX  ?= /usr/local
BINDIR   = $(PREFIX)/bin

# ─── Targets ──────────────────────────────────────────────────────────────────

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)
