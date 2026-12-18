#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-dbanalyzer
BASEDIR =$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(INDEPPATH)

install:
#	install man pages
	-mkdir -p $(PACKAGEDIR)/usr/share/man/man1

	$(INSTALL) debian/maxdb.1 $(PACKAGEDIR)/usr/share/man/man1/dbanalyzer.1
