#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/libsqlod75

install:
	-mkdir -p $(PACKAGEDIR)/usr/lib

	$(INSTALL) -m 644 shared-libs/libsqlod.so $(PACKAGEDIR)/usr/lib/libsqlod.so.$(ODBCVERSION)
	$(INSTALL) -m 644 shared-libs/libodcompr.so $(PACKAGEDIR)/usr/lib/libodcompr.so.$(ODBCVERSION)
