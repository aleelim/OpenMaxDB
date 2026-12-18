
PYDIR     = MaxDB_DEV/usr/misc/sapdb
SODIR     = MaxDB_DEV/usr/misc/sapdb/python-py$(PYVER)
PKGDIR    = debian/python-maxdb
DOCDIR    = $(PKGDIR)/usr/share/doc/python-maxdb
INST_MODE = -m 644

install:
	-mkdir -p $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb

#
#	create compatibility link
#
	-(cd $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages && \
	  ln -s sdb sapdb)

#
#	install python modules
#
	$(INSTALL) $(INST_MODE) $(PYDIR)/dbapi.py \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/dbapi.py

	$(INSTALL) $(INST_MODE) $(PYDIR)/dbm.py \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/dbm.py

	$(INSTALL) $(INST_MODE) $(PYDIR)/sql.py \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/sql.py

	$(INSTALL) $(INST_MODE) $(SODIR)/__init__.py \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/__init__.py

	$(INSTALL) $(INST_MODE) $(SODIR)/dbmmodule.so \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/dbmmodule.so

	$(INSTALL) $(INST_MODE) $(SODIR)/sqlmodule.so \
	   $(PKGDIR)/usr/lib/python$(PYDVER)/site-packages/sdb/sqlmodule.so

#
#	docs
#
	-mkdir -p $(DOCDIR)

	$(INSTALL) $(INST_MODE) debian/python.README \
	   $(DOCDIR)/python-maxdb.README

	$(INSTALL) $(INST_MODE) debian/instdb-demo.py \
	   $(DOCDIR)/instdb-demo.py

	$(INSTALL) $(INST_MODE) debian/optlib.py \
	   $(DOCDIR)/optlib.py
