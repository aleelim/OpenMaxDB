#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-server-$(MAXDBVERSION)
BASEDIR=$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(MAXDBVERSION)

# list of filenames to hard link with x_server
XPRGLIST=x_diagnose x_cons xtracesort x_stop

install:
#       create hard links for x_* executables
	for fname in $(XPRGLIST); do    \
            echo hard link for $$fname; \
            ln $(BASEDIR)/bin/xkernprot \
	       $(BASEDIR)/bin/$$fname;  \
        done

#       fix permission:
	chmod 2555 $(BASEDIR)/pgm
	chmod 6551 $(BASEDIR)/pgm/dbmsrv
	chmod 6750 $(BASEDIR)/pgm/dbmverifypw
	chmod 2555 $(BASEDIR)/bin

#	make lapps.py executable to make lintian happy
	chmod ug+x $(BASEDIR)/env/lapps.py

#
#	add symbolic links
#
	(cd $(BASEDIR)/bin                         \
	 && ln -s ../../../../bin/dbmcli dbmcli    \
	 && ln -s ../../../../bin/python x_python)

	(cd $(BASEDIR)/pgm                         \
	 && ln -s ../../../../bin/python python)


.PHONY: install
