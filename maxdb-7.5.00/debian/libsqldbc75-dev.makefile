#!/usr/bin/make -f

PACKAGENAME   = libsqldbc75-dev
PACKAGEDIR    = $(INSTALLBASEDIR)/$(PACKAGENAME)

install:
	-mkdir -p $(PACKAGEDIR)/usr/bin
	-mkdir -p $(PACKAGEDIR)/usr/include/maxdb
	-mkdir -p $(PACKAGEDIR)/usr/lib
	-mkdir -p $(PACKAGEDIR)/usr/share/doc/$(PACKAGENAME)/examples/HelloWorld
	-mkdir -p $(PACKAGEDIR)/usr/share/man/man1

#	add missing comment signs to text after #endif pragma in SQLDBC_C.h
	sed '/^#endif/ s%#endif[ \t] *\(.*\)%#endif /* \1 */%' \
		$(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/incl/SQLDBC_C.h \
		> $(PACKAGEDIR)/usr/include/maxdb/SQLDBC_C.h
	chmod 644 $(PACKAGEDIR)/usr/include/maxdb/SQLDBC_C.h


	$(INSTALL) -m 644 $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/incl/SQLDBC.h \
		$(PACKAGEDIR)/usr/include/maxdb/SQLDBC.h
	$(INSTALL) -m 644 $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/incl/SQLDBC_Types.h \
		$(PACKAGEDIR)/usr/include/maxdb/SQLDBC_Types.h

#	currently there are no static lib versions available
#	$(INSTALL) -m 644 $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/lib/libSQLDBC.a \
#		$(PACKAGEDIR)/usr/lib/libSQLDBC.a
#	$(INSTALL) -m 644 $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/lib/libSQLDBC_C.a \
#		$(PACKAGEDIR)/usr/lib/libSQLDBC_C.a

#
#	Install examples
#

	$(INSTALL) -m 644 $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/doc/examples/HelloWorld/HelloWorld.cpp \
		$(PACKAGEDIR)/usr/share/doc/$(PACKAGENAME)/examples/HelloWorld/HelloWorld.cpp

	sed -e "s%^CPPFLAGS.*$$%CPPFLAGS = -I/usr/include/maxdb%" \
	    -e "s%^LIBS.*$$%LIBS     = -lSQLDBC%"                 \
	    $(CURDIR)/MaxDB_DEV/usr/sdk/sqldbc/doc/examples/HelloWorld/Makefile \
	   >> $(PACKAGEDIR)/usr/share/doc/$(PACKAGENAME)/examples/HelloWorld/Makefile
	chmod 644 $(PACKAGEDIR)/usr/share/doc/$(PACKAGENAME)/examples/HelloWorld/Makefile

#
#	 soft link to shared lib
#
	(cd $(PACKAGEDIR)/usr/lib && ln -s libSQLDBC.so.$(SQLDBCVERSION) libSQLDBC.so)
	(cd $(PACKAGEDIR)/usr/lib && ln -s libSQLDBC_C.so.$(SQLDBCVERSION) libSQLDBC_C.so)

#
#	install doxygen generated html documentation
#
	cp -r MaxDB_DEV/usr/sdk/sqldbc/doc/html \
	      $(PACKAGEDIR)/usr/share/doc/$(PACKAGENAME)

#
#	install sqldbc_cons and man-page
#

	$(INSTALL_PROGRAM) $(CURDIR)/MaxDB_DEV/usr/bin/sqldbc_cons $(PACKAGEDIR)/usr/bin/sqldbc_cons

	$(INSTALL) -m 644 $(CURDIR)/debian/sqldbc_cons.1 $(PACKAGEDIR)/usr/share/man/man1/sqldbc_cons.1
