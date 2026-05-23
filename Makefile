# Имя результирующего исполняемого файла
TARGET = osub

# Компилятор
CC = gcc

# Флаги компиляции (-Ilibs позволяет писать #include <cJSON.h>)
CFLAGS = -Wall -Wextra -Os -DCJSON_HIDE_SYMBOLS -Ilibs

# Флаги линковщика (подключаемые библиотеки)
LIBS = -lcurl

# Список исходных файлов кода. Теперь здесь ТОЛЬКО main.c!
SRCS = main.c

# Теперь в OBJS попадет только main.o
OBJS = $(SRCS:.c=.o)

# Главная цель
all: $(TARGET)

# Сборка готового бинарника
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS) $(LIBS)

# Правило компиляции .c в .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка проекта (удалит main.o и сам osub, не трогая папку libs)
clean: 
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean