#!/usr/bin/make -f

PACKAGEDIR=$(INSTALLBASEDIR)/maxdb-server
BASEDIR   =$(PACKAGEDIR)/$(MAXDBLIBDIR)/$(INDEPPATH)

# list of filenames to hard link with x_server
XPRGLIST=xbackup xuser x_cons x_start x_stop

export XPRGLIST
export BASEDIR

install:
#       install config file
	$(INSTALL) -m 0444 debian/maxdb.conf $(PACKAGEDIR)/etc/maxdb/maxdb.conf
#
#       install startup files in /etc/init.d
	$(INSTALL) debian/maxdb-xserver $(PACKAGEDIR)/etc/init.d/maxdb-xserver
	$(INSTALL) debian/maxdb-server.initscript $(PACKAGEDIR)/etc/init.d/maxdb-server
#

#       create hard links for x_* executables
	for fname in $$XPRGLIST; do \
            echo hard link for $$fname; \
            ln $$BASEDIR/bin/x_server $$BASEDIR/bin/$$fname; \
        done

#       fix permissions:
	chmod 6511 $(BASEDIR)/bin/getdbroot
	chmod 2555 $(BASEDIR)/pgm
	chmod 6555 $(BASEDIR)/pgm/vserver
	chmod 2500 $(BASEDIR)/pgm/starter
	chmod 4510 $(BASEDIR)/pgm/starter/sdbstarter
	chmod 2500 $(BASEDIR)/pgm/starter
	chmod 4510 $(BASEDIR)/pgm/starter/sdbstarter

	chmod 2555 $(BASEDIR)/bin
	chmod 2500 $(BASEDIR)/bin/starter
	chmod 4510 $(BASEDIR)/bin/starter/sdbstarter

.PHONY: install
