DESTDIR=.

Show: Show.c
	cc $< -o $@ -lncursesw


install: Show
	install -D "$<" "$(DESTDIR)/usr/bin/$<"

clean:
	rm -f *~ *.o Show a.out