#
# creates SAP DB tools
#    1. create base tools which are created by Makefiles
#    2. calls 'imf alltools' to create the remaining tools
#
TOOL=/work/maxdb/maxdb-buildtools
BUILDDIR=/work/maxdb/maxdb-buildtools
INSTDIR=/usr/sapdb/devtools

all: base basescripts alltools checkRegistryDir

include makedirs.mk

#
# creates everything made by Makefiles
#
base: targetdirs
	(cd sys/src/base;  $(MAKE) && $(MAKE) install)

#
# unpacks scripts required for basic vmake execution
#
basescripts: targetdirs
	$(MAKE) -f basescripts.mk install

#
# runs vmake to create remaining tools
#
alltools:
	$(BUILDDIR)/envexec $(BUILDDIR) $(TOOL) perl $(TOOL)/bin/imf.pl -i alltools.mac

#
# check that /usr/spool/sql/config exists
#
checkRegistryDir:
	if [ \( ! -d /usr/spool/sql/config \) -a -z "${NOREG}" ];\
	then \
		echo "**********************************************************************";\
		echo "*** Run $(TOOL)/bin/prepare_inst.pl as root";\
		echo "*** to create the global SAP DB registry    ";\
		echo "***";\
		echo "*** (or export NOREG=1 to build without registration)";\
		echo "**********************************************************************";\
		exit 1;\
	fi
#
# copies make result to a different directory
#
#installonly:
#	-if [ ! -d $(INSTDIR) ]; then mkdir -p $(INSTDIR); fi
#	(cd $(TOOL) > /dev/null; tar cf - .) | (cd $(INSTDIR) >/dev/null; tar xf -)
#	@echo Registration script missing

install: all installonly

#
# calls the registration script to make the tool location
#    known to the source install script
#
#registeronly:
#	@echo Registration script missing
#
#register: all registeronly

clean:
	(cd sys/src/base; $(MAKE) clean)
	-rm -rf sys/wrk

distclean: clean
	-rm -rf $(TOOL)/bin $(TOOL)/incl $(TOOL)/lib $(TOOL)/pgm $(TOOL)/data $(TOOL)/src $(TOOL)/Posix $(TOOL)/gnu
	-rm -rf usr tmp
	-rm -rf autom4te.cache config.log
	-rm -rf sys/src/base/Makefile \
                 sys/src/base/Makedefs \
                 sys/src/base/concom/Makefile \
                 sys/src/base/mf/makefile \
                 sys/src/base/mfcline/Makefile \
                 sys/src/base/ptoc/Makefile \
                 sys/src/base/ptoc/Makedefs \
                 sys/src/base/ptoc/libpc/Makefile \
                 sys/src/base/ptoc/pcomp/Makefile \
                 sys/src/base/ptoc/ptoc/Makefile \
                 sys/src/base/ptoc/sqlsrc/Makefile \
                 sys/src/base/ptoc/tools/Makefile \
                 sys/src/base/ptoc/tools/eyacc/Makefile \
                 sys/src/base/ptoc/tools/makedepend/Makefile \
                 sys/src/base/ptoc/tools/mkvers/Makefile \
                 sys/src/base/ptoc/tools/tws/Makefile \
                 sys/src/base/sizeof/Makefile \
                 sys/src/base/vdistrib/Makefile \
                 sys/src/base/vmake/Makefile \
                 sys/src/base/inc/devconfig.h \
                 sys/src/base/vmake/devconfig.h \
                 sys/src/base/ptoc/include/devconfig.h \
                 Makefile \
                 makedirs.mk \
                 basescripts.mk
