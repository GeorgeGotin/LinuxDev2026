SUBDIRS = po

bin_PROGRAMS = guesser
guesser_SOURCES = guesser.c
guesser_LDADD = $(LIBINTL)
AM_CPPFLAGS = -DLOCALEDIR=\"$(localedir)\"

man1_MANS = guesser.1
CLEANFILES = mainpage.md guesser.1

all-local: doxygen-doc/html/index.html guesser.1

mainpage.md: guesser
	printf '# Guesser\n\n~~~\n' > $@
	LC_ALL=C ./guesser --help >> $@
	echo '~~~' >> $@

doxygen-doc/html/index.html: mainpage.md Doxyfile $(srcdir)/guesser.c
	$(DOXYGEN) Doxyfile

guesser.1: guesser
	LC_ALL=C $(HELP2MAN) --no-info --name="Number guessing game" -o $@ ./guesser

install-data-local: doxygen-doc/html/index.html
	$(MKDIR_P) "$(DESTDIR)$(docdir)/html"
	cp -R doxygen-doc/html/. "$(DESTDIR)$(docdir)/html/"

uninstall-local:
	rm -rf "$(DESTDIR)$(docdir)/html"

clean-local:
	rm -rf doxygen-doc