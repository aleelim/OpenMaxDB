#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-dbmcli
BASEDIR =$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(INDEPPATH)

install:
#	create link
	-mkdir -p $(BASEDIR)/bin
	-mkdir -p $(PACKAGEDIR)/usr/share/man/man1
	$(INSTALL) debian/dbmcli.1 $(PACKAGEDIR)/usr/share/man/man1/dbmcli.1
	$(INSTALL) debian/maxdb.1  $(PACKAGEDIR)/usr/share/man/man1/dbmgetf.1
	(cd $(PACKAGEDIR)/usr/share/man/man1 &&	\
		gzip -9 dbmcli.1 && \
		ln -s dbmcli.1.gz dbmcli-wrapper.1.gz)
