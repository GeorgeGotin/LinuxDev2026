DESTDIR=.

range: range.c
	cc $< -O0 -g -o $@

test: range
	gdb -nx -q -batch -x test_5.gdb ./range > test_5.log
	grep '^@@@' test_5.log > test_5.out
	diff -u test_5.out test_5.ref
	gdb -nx -q -batch -x test_list.gdb ./range > test_list.log
	grep '^@@@' test_list.log > test_list.out
	diff -u test_list.out test_list.ref

clean:
	rm -f *~ *.o range a.out test_5.log test_5.out test_list.log test_list.out