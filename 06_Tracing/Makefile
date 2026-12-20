GENERATES = move libprotect.so
TRASH = *.o *~ o.* *.a *.so *.out

CFLAGS = -Wall -fPIC

all: $(GENERATES)

move:   move.c
	cc $(CFLAGS) $^ -o $@

libprotect.so: protect.c
	cc $(CFLAGS) -shared $^ -o $@ -ldl


test: move libprotect.so
	bash test.sh
	

trash_clean:
	rm -f $(TRASH)

clean: trash_clean
	rm -rf $(GENERATES)