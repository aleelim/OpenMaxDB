#!/usr/bin/make -f

PACKAGENAME = libsqlod75-dev
PACKAGEDIR  = $(INSTALLBASEDIR)/$(PACKAGENAME)

install:
	-mkdir -p $(PACKAGEDIR)/usr/lib

#	 soft link to shared lib
	(cd $(PACKAGEDIR)/usr/lib && \
	 ln -s libsqlod.so.$(ODBCVERSION) libsqlod.so && \
	 ln -s libodcompr.so.$(ODBCVERSION) libodcompr.so)
