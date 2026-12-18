
PYDIR     = MaxDB_DEV/usr/misc/sapdb
SODIR     = MaxDB_DEV/usr/misc/sapdb/python-py$(PYVER)
PKGDIR    = debian/python-maxdb-loader
DOCDIR    = $(PKGDIR)/usr/share/doc/python-maxdb-loader
INST_MODE = -m 644

install:
	-mkdir -p $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb

#
#	install python modules
#
	$(INSTALL) $(INST_MODE) $(PYDIR)/loader.py \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/loader.py

	$(INSTALL) $(INST_MODE) $(SODIR)/loadermodule.so \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/loadermodule.so

#
#	docs
#
	-mkdir -p $(DOCDIR)

	$(INSTALL) $(INST_MODE) debian/python-loader.README \
	   $(DOCDIR)/python-maxdb-loader.README
