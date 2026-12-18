#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-webtools
BASEDIR   =$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(INDEPPATH)


install:
#       config files for wahttp
	echo /etc/maxdb/WebAgent75.ini > $(PACKAGEDIR)/etc/maxdb/wahttp.conf
#       WebAgent.ini store passwords in plain text, do not allow everyone to
#       read those
	chmod o-r $(PACKAGEDIR)/etc/maxdb/wahttp.conf

	sed -f $(INSTALLBASEDIR)/webagent.ini.sed \
		$(BUILDDIR)/config/WebAgent75.ini \
		> $(PACKAGEDIR)/etc/maxdb/WebAgent75.ini
	$(INSTALL) -D -p $(INSTALLBASEDIR)/wahttp $(PACKAGEDIR)/usr/bin/wahttp

#	install pseudo man-page
	$(INSTALL) -D -p debian/maxdb.1 \
		$(PACKAGEDIR)/usr/share/man/man1/wahttp.1

.PHONY: install
