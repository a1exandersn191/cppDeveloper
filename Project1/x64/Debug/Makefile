# Компиляторы
CC_LINUX = gcc
CC_WINDOWS = x86_64-w64-mingw32-gcc

# Флаги компиляции
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = 

# Имена исполняемых файлов
TARGET_LINUX = app_linux
TARGET_WINDOWS = app_windows.exe

# Исходные файлы
SRCS = main.c
OBJS = $(SRCS:.c=.o)

# Паттерн для удаляемых файлов
TXT_FILES = *.txt

.PHONY: all linux windows run run_linux run_windows clean

# Цель по умолчанию - компилирует для текущей ОС
all:
	@if [ "$(OS)" = "Windows_NT" ]; then \
		$(MAKE) windows; \
	else \
		$(MAKE) linux; \
	fi

# Компиляция для Linux
linux: $(TARGET_LINUX)

$(TARGET_LINUX): $(SRCS)
	$(CC_LINUX) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Скомпилировано для Linux: $@"

# Компиляция для Windows (требует установленного mingw-w64)
windows: $(TARGET_WINDOWS)

$(TARGET_WINDOWS): $(SRCS)
	$(CC_WINDOWS) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Скомпилировано для Windows: $@"

# Запуск для текущей ОС
run:
	@if [ "$(OS)" = "Windows_NT" ]; then \
		$(MAKE) run_windows; \
	else \
		$(MAKE) run_linux; \
	fi

# Запуск на Linux
run_linux: linux
	@echo "Запуск приложения на Linux..."
	./$(TARGET_LINUX)

# Запуск на Windows (требует Wine или родной Windows)
run_windows: windows
	@echo "Запуск приложения на Windows..."
	@if command -v wine >/dev/null 2>&1; then \
		wine $(TARGET_WINDOWS); \
	else \
		echo "Wine не установлен. Запустите $(TARGET_WINDOWS) в Windows"; \
	fi

# Очистка скомпилированных файлов и txt файлов
clean:
	rm -f $(TARGET_LINUX) $(TARGET_WINDOWS) $(OBJS)
	rm -f $(TXT_FILES)
	@echo "Очищено: исполняемые файлы, объектные файлы и txt файлы"

# Помощь
help:
	@echo "Доступные команды:"
	@echo "  make all       - компиляция для текущей ОС"
	@echo "  make linux     - компиляция для Linux"
	@echo "  make windows   - компиляция для Windows (требует mingw-w64)"
	@echo "  make run       - запуск для текущей ОС"
	@echo "  make run_linux - компиляция и запуск на Linux"
	@echo "  make run_windows - компиляция и запуск на Windows (через wine)"
	@echo "  make clean     - удаление скомпилированных файлов и txt файлов"
	@echo "  make help      - показать эту справку"