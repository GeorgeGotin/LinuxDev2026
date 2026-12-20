GENERATES = maze maze_1 maze_2 maze_3
TRASH = *.o *~ o.* *.a *.so *.out maze_*.c

CFLAGS = -Wall -fPIC

all: $(GENERATES)

run: all
	./maze
	./maze_1 8
	./maze_2 ' @' 9
	./maze_3 42 ' @' 9

$(GENERATES): %: %.c
	cc $(CFLAGS) $^ -o $@

mods:maze_1.c maze_2.c maze_3.c

maze_1.c: maze.c diff_1.patch
	patch -o $@  $< < $(word 2,$^)
maze_2.c: maze_1.c diff_2.patch
	patch -o $@  $< < $(word 2,$^)
maze_3.c: maze_2.c diff_3.patch
	patch -o $@  $< < $(word 2,$^)

trash_clean:
	rm -f $(TRASH)

clean: trash_clean
	rm -rf $(GENERATES)