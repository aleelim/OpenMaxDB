#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-sqlcli
BASEDIR =$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(INDEPPATH)

install:
#	install man pages
	-mkdir -p $(PACKAGEDIR)/usr/share/man/man1

	$(INSTALL) debian/maxdb.1 $(PACKAGEDIR)/usr/share/man/man1/sqlcli.1
	(cd $(PACKAGEDIR)/usr/share/man/man1 && \
		gzip -9 sqlcli.1 && \
		ln -s sqlcli.1.gz sqlcli-wrapper.1.gz)
