# @file
# Makefile

# @description 
# Projeyi derlemek,çalıştırmak ve temizlemek için bu dosya oluşturulmuştur.

# @assignment 
# Proje 1

# @date 
# 25.11.2026 - 23.18

# @author 
# Fatma Akcan
# fatma.akcan@stu.fsm.edu.tr

CC = gcc
CFLAGS = -Wall -c
LDFLAGS = -Wall

TARGET = restoran
OBJS = main.o Proje1.o

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c Proje1.h
	$(CC) $(CFLAGS) main.c

Proje1.o: Proje1.c Proje1.h
	$(CC) $(CFLAGS) Proje1.c

run: $(TARGET)
	./$(TARGET)

clean:
	if exist main.o del /Q main.o
	if exist Proje1.o del /Q Proje1.o
	if exist $(TARGET).exe del /Q $(TARGET).exe