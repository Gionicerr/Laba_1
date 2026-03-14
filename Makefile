CC = gcc

TARGET = main

OBJS = main.o string.o type.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c
	$(CC) -c main.c

string.o: string.c
	$(CC) -c string.c

type.o: type.c
	$(CC) -c type.c

clean:
	rm -f $(OBJS) $(TARGET)