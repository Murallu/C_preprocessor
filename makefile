CC = gcc
target = main.o comment_removal.o my_header.o macro_replace1.o

exe: $(target)
		$(CC) $(target) -o exe

main.o: main.c
	$(CC) -c main.c

comment_removal.o: comment_removal.c
	$(CC) -c comment_removal.c

my_header.o: my_header.c
	$(CC) -c my_header.c

macro_replace1.o: macro_replace1.c
	$(CC) -c macro_replace1.c

clean: 
		@echo "cleaning up..."
		del *.o exe