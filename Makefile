TARGET = osub

CC = gcc

CFLAGS = -Wall -Wextra -Os -DCJSON_HIDE_SYMBOLS -Ilibs

LIBS = -lcurl

SRCS = main.c folderreader.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean: 
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean