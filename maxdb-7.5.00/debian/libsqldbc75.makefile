#!/usr/bin/make -f

PACKAGEDIR    = $(INSTALLBASEDIR)/libsqldbc75

install:
	-mkdir -p $(PACKAGEDIR)/usr/lib

	$(INSTALL) -m 644 shared-libs/libSQLDBC.so $(PACKAGEDIR)/usr/lib/libSQLDBC.so.$(SQLDBCVERSION)
	$(INSTALL) -m 644 shared-libs/libSQLDBC_C.so $(PACKAGEDIR)/usr/lib/libSQLDBC_C.so.$(SQLDBCVERSION)

