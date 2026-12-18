# @(#)pcomp/make.head		2.0.6  1997-05-12  SQL DBS
#	New makefile for eyacc-version; EF4: 11-08-86 WB

include ../Makedefs

PTOC    = ptoc -Xx

MKVERS  = ../tools/mkvers/mkvers
MKDEP   = ../tools/makedepend/makedepend
TWS     = ../tools/tws/tws
YACC    = ../tools/eyacc/eyacc
MKRULES = ../tools/makedepend/mkrules
XINSTALL = sh ../tools/install/install

INCL    = -I../common
INKL    = -I../include
DEFS    = -DOPTIMIZING -DFLEX -DNO_ENUM -D__PTOCLIB__
CFLAGS  = $(CCFLAGS) -c $(DEFS) $(INCL) $(INKL) $(DEBUG) $(PGENC_CCFLAGS)
PFLAGS  = $(PCFLAGS) -ypc $(DEFS) $(INCL) $(DEBUG)

LIBSQLPTC = ../libpc/libsqlptc.a

ifneq ($(CCFLAGS32),)
CFLAGS += $(CCFLAGS32)
LDFLAGS += $(CCFLAGS32)
LIBSQLPTC = ../libpc/libsqlptc_32.a
endif

USRLIB  = $(ROOT)/usr/lib
OWN	= bin
GRP	= bin
PFX	=

include make.files


pgenc:  Version.o $(OBJECTS) $(PGRAMOBJ) $(OPTOBJ) $(LIBSQLPTC)
	$(LD) $(OPTIONS) $(LDFLAGS) $(PGENC_LDFLAGS) -o pgenc Version.o \
		$(OBJECTS) $(PGRAMOBJ) $(OPTOBJ) \
		$(LIBSQLPTC)

xpgenc: Version.o $(OBJECTS) $(PGRAMOBJ) $(OPTOBJ) $(LIBSQLPTC)
	$(LD) $(OPTIONS) $(LDFLAGS) $(PGENC_LDFLAGS) -o pgenc Version.o \
		$(OBJECTS) $(PGRAMOBJ) $(OPTOBJ) \
		$(LIBSQLPTC)

cfiles: $(XCFILES)

install: pgenc
	$(XINSTALL) $(TOOL)/lib/pgenc pgenc

Version.o: Version.c
	$(CC) $(CFLAGS) -c Version.c

Version.c: Version.number $(SOURCES)
	rm -f Version.c
	$(MKVERS) `cat Version.number` $(SOURCES) > Version.c

y.tab.o: y.tab.c
	$(CC) $(CFLAGS) -c y.tab.c

y.tab.c y.tab.h ../pcomp/y.tab.c ../pcomp/y.tab.h : \
	../pgram/pgram.y \
	../pgram/f.head.h \
	../pgram/f.decls.h \
	../pgram/f.body.h
	rm -f y.tab.c y.tab.h
	$(YACC) ../pgram/pgram.y > y.out
	/bin/sh ./fixgram y.tab.c

tokens.i tokenstrings.c ../pcomp/tokens.i ../pcomp/tokenstrings.c: y.tab.h
	rm -f tokens.i tokenstrings.c
	/bin/sh ./fixtokens y.tab.h

libptc/whoami.h: ../libpc/whoami.h
	rm -rf libptc
	mkdir libptc
	cp ../libpc/whoami.h libptc/whoami.h

# END OF MAKEHEAD

_pascl_i.o: _pascl_i.c
	$(CC) -c $(CFLAGS) _pascl_i.c

atox.o: ../pascl/atox.c
	$(CC) -c $(CFLAGS) ../pascl/atox.c

decls.o: ../pascl/decls.c
	$(CC) -c $(CFLAGS) ../pascl/decls.c

init.o: init.c
	$(CC) -c $(CFLAGS) init.c

initialize.o: ../pascl/initialize.c
	$(CC) -c $(CFLAGS) ../pascl/initialize.c

p1m2.o: p1m2.c
	$(CC) -c $(CFLAGS) p1m2.c

pascalalloc.o: ../pascl/pascalalloc.c
	$(CC) -c $(CFLAGS) ../pascl/pascalalloc.c

pcomp.o: pcomp.c
	$(CC) -c $(CFLAGS) pcomp.c

putilities.o: ../pascl/putilities.c
	$(CC) -c $(CFLAGS) ../pascl/putilities.c

sem.o: sem.c
	$(CC) -c $(CFLAGS) sem.c

semutil.o: semutil.c
	$(CC) -c $(CFLAGS) semutil.c

symtab.o: symtab.c
	$(CC) -c $(CFLAGS) symtab.c

sysprocs.o: sysprocs.c
	$(CC) -c $(CFLAGS) sysprocs.c

_common_i.o: _common_i.c
	$(CC) -c $(CFLAGS) _common_i.c

_shifts.o: ../common/_shifts.c
	$(CC) -c $(CFLAGS) ../common/_shifts.c

commonalloc.o: ../common/commonalloc.c
	$(CC) -c $(CFLAGS) ../common/commonalloc.c

csg.o: ../common/csg.c
	$(CC) -c $(CFLAGS) ../common/csg.c

dumpsym.o: ../common/dumpsym.c
	$(CC) -c $(CFLAGS) ../common/dumpsym.c

dumptree.o: dumptree.c
	$(CC) -c $(CFLAGS) dumptree.c

fold.o: ../common/fold.c
	$(CC) -c $(CFLAGS) ../common/fold.c

stab.o: ../common/stab.c
	$(CC) -c $(CFLAGS) ../common/stab.c

utilities.o: utilities.c
	$(CC) -c $(CFLAGS) utilities.c

genc.o: genc.c
	$(CC) -c $(CFLAGS) genc.c

genc_util.o: ../common/genc_util.c
	$(CC) -c $(CFLAGS) ../common/genc_util.c

genc_typ.o: genc_typ.c
	$(CC) -c $(CFLAGS) genc_typ.c

util.o: ../common/util.c
	$(CC) -c $(CFLAGS) ../common/util.c

dump_hdg.o: dump_hdg.c
	$(CC) -c $(CFLAGS) dump_hdg.c

_optimizer_i.o: _optimizer_i.c
	$(CC) -c $(CFLAGS) _optimizer_i.c

kludge2.o: ../optimizer/kludge2.c
	$(CC) -c $(CFLAGS) ../optimizer/kludge2.c

optdriver.o: optdriver.c
	$(CC) -c $(CFLAGS) optdriver.c

optm1.o: optm1.c
	$(CC) -c $(CFLAGS) optm1.c

optm15.o: optm15.c
	$(CC) -c $(CFLAGS) optm15.c

optm2.o: optm2.c
	$(CC) -c $(CFLAGS) optm2.c

optm3.o: optm3.c
	$(CC) -c $(CFLAGS) optm3.c

optm5.o: optm5.c
	$(CC) -c $(CFLAGS) optm5.c

optm6.o: optm6.c
	$(CC) -c $(CFLAGS) optm6.c

optm7.o: optm7.c
	$(CC) -c $(CFLAGS) optm7.c

optm8.o: optm8.c
	$(CC) -c $(CFLAGS) optm8.c

optm9.o: optm9.c
	$(CC) -c $(CFLAGS) optm9.c

set_util.o: ../optimizer/set_util.c
	$(CC) -c $(CFLAGS) ../optimizer/set_util.c

temp_util.o: temp_util.c
	$(CC) -c $(CFLAGS) temp_util.c

yycopy.o: ../pgram/yycopy.c
	$(CC) -c $(CFLAGS) ../pgram/yycopy.c

yycosts.o: ../pgram/yycosts.c
	$(CC) -c $(CFLAGS) ../pgram/yycosts.c

yyerror.o: ../pgram/yyerror.c
	$(CC) -c $(CFLAGS) ../pgram/yyerror.c

yyget.o: ../pgram/yyget.c
	$(CC) -c $(CFLAGS) ../pgram/yyget.c

yylex.o: ../pgram/yylex.c
	$(CC) -c $(CFLAGS) ../pgram/yylex.c

yyoptions.o: ../pgram/yyoptions.c
	$(CC) -c $(CFLAGS) ../pgram/yyoptions.c

yypanic.o: ../pgram/yypanic.c
	$(CC) -c $(CFLAGS) ../pgram/yypanic.c

yyparse.o: ../pgram/yyparse.c
	$(CC) -c $(CFLAGS) ../pgram/yyparse.c

yyprint.o: ../pgram/yyprint.c
	$(CC) -c $(CFLAGS) ../pgram/yyprint.c

yyput.o: ../pgram/yyput.c
	$(CC) -c $(CFLAGS) ../pgram/yyput.c

yyrecover.o: ../pgram/yyrecover.c
	$(CC) -c $(CFLAGS) ../pgram/yyrecover.c

yyseman.o: ../pgram/yyseman.c
	$(CC) -c $(CFLAGS) ../pgram/yyseman.c

subr.o: ../pgram/subr.c
	$(CC) -c $(CFLAGS) ../pgram/subr.c

error.o: ../pgram/error.c
	$(CC) -c $(CFLAGS) ../pgram/error.c

# DO NOT DELETE THIS LINE -- make depend depends on it.

y.tab.o: ../pgram/0.h ../common/csg.def ../common/hdg.def
y.tab.o: ../common/globals.ci ../common/_strings.ch ../common/symtab.ci
y.tab.o: ../common/trees.ci ../common/csg.i ../common/opcode.i
y.tab.o: ../common/stab.h ../pascl/pascal_opc.i ../pascl/globals1.ci
y.tab.o: ../pascl/glob1const.ci ../pascl/glob1type.ci ../pascl/glob1var.ci
y.tab.o: ../pascl/symtab.ch ../pascl/pascalalloc.h ../pascl/sflags.def
y.tab.o: ../pgram/yy.h ../pcomp/y.tab.h ../pgram/f.decls.h
y.tab.o: ../common/machdep.h
_pascl_i.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
_pascl_i.o: ../common/trees.i ../pascl/globals1.i ../pascl/glob1const.i
_pascl_i.o: ../pascl/glob1type.i ../pascl/glob1var.i ../pascl/symtab.h
_pascl_i.o: ../pascl/sysprocs.h ../pascl/scanner.h ../pascl/p1m2.h
_pascl_i.o: ../pascl/_pascl_i.h
decls.o: ../common/globals.ci ../common/_strings.ch ../common/symtab.ci
decls.o: ../common/trees.ci ../gram/manifest ../common/stab.h
decls.o: ../libpc/h00vars.h ../libpc/whoami.h ../pascl/sflags.def
decls.o: ../common/machdep.h
init.o: ../common/csg.def ../common/globals.i ../common/_strings.h
init.o: ../common/symtab.i ../common/trees.i ../common/csg.i
init.o: ../common/opcode.i ../common/_shifts.h ../common/utilities.h
init.o: ../pascl/globals1.i ../pascl/glob1const.i ../pascl/glob1type.i
init.o: ../pascl/glob1var.i ../pascl/p1m2.h ../pascl/init.h
initialize.o: ../common/globals.ci ../common/_strings.ch ../common/symtab.ci
initialize.o: ../common/trees.ci ../common/stab.h ../pascl/sflags.def
initialize.o: ../pascl/symtab.ch ../common/opcode.i ../common/csg.def
initialize.o: ../common/csg.i ../common/hdg.def ../gram/data.h
initialize.o: ../pascl/globals1.ci ../pascl/glob1const.ci
initialize.o: ../pascl/glob1type.ci ../pascl/glob1var.ci
p1m2.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
p1m2.o: ../common/trees.i ../common/stab.h ../pascl/globals1.i
p1m2.o: ../pascl/glob1const.i ../pascl/glob1type.i ../pascl/glob1var.i
p1m2.o: ../pascl/scanner.h ../pascl/pcexit.h ../pascl/p1m2.h
pascalalloc.o: ../common/stab.h
pcomp.o: ../common/csg.def ../common/globals.i ../common/_strings.h
pcomp.o: ../common/symtab.i ../common/trees.i ../common/opcode.i
pcomp.o: ../common/_common_i.h ../common/stab.h ../common/utilities.h
pcomp.o: ../common/dumpsym.h ../common/dumptree.h ../pascl/globals1.i
pcomp.o: ../pascl/glob1const.i ../pascl/glob1type.i ../pascl/glob1var.i
pcomp.o: ../pascl/_pascl_i.h ../pascl/scanner.h ../pascl/yyparse.h
pcomp.o: ../pascl/symtab.h ../pascl/decls.h ../pascl/p1m2.h ../pascl/pcexit.h
pcomp.o: ../gram/codeservice.h ../pcomp/tokens.i ../common/machdep.h
putilities.o: ../pgram/0.h
sem.o: ../common/csg.def ../common/hdg.def ../pascl/sflags.def
sem.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
sem.o: ../common/trees.i ../common/csg.i ../common/opcode.i
sem.o: ../common/_shifts.h ../common/stab.h ../common/csg.h ../common/fold.h
sem.o: ../common/utilities.h ../pascl/globals1.i ../pascl/glob1const.i
sem.o: ../pascl/glob1type.i ../pascl/glob1var.i ../pascl/pascal_opc.i
sem.o: ../pascl/symtab.h ../pascl/sysprocs.h ../pascl/decls.h
sem.o: ../pascl/semutil.h ../pascl/init.h ../pascl/pascalalloc.h
sem.o: ../pascl/p1m2.h ../pascl/sem.h
semutil.o: ../common/csg.def ../common/hdg.def ../pascl/sflags.def
semutil.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
semutil.o: ../common/trees.i ../common/opcode.i ../common/csg.h
semutil.o: ../common/csg.i ../common/fold.h ../common/stab.h
semutil.o: ../common/utilities.h ../common/_shifts.h ../pascl/globals1.i
semutil.o: ../pascl/glob1const.i ../pascl/glob1type.i ../pascl/glob1var.i
semutil.o: ../pascl/symtab.h ../pascl/p1m2.h ../pascl/initialize.h
semutil.o: ../pascl/semutil.h
symtab.o: ../common/machdep.h ../common/csg.def ../common/hdg.def
symtab.o: ../pascl/sflags.def ../common/globals.i ../common/_strings.h
symtab.o: ../common/symtab.i ../common/trees.i ../common/fold.h
symtab.o: ../common/stab.h ../common/_shifts.h ../common/utilities.h
symtab.o: ../pascl/globals1.i ../pascl/glob1const.i ../pascl/glob1type.i
symtab.o: ../pascl/glob1var.i ../pascl/init.h ../pascl/p1m2.h
symtab.o: ../pascl/semutil.h ../pascl/sysprocs.h ../pascl/decls.h
symtab.o: ../pascl/pascalalloc.h ../pascl/symtab.h
sysprocs.o: ../common/machdep.h ../common/csg.def ../common/hdg.def
sysprocs.o: ../pascl/sflags.def ../common/globals.i ../common/_strings.h
sysprocs.o: ../common/symtab.i ../common/trees.i ../common/csg.i
sysprocs.o: ../common/opcode.i ../common/_shifts.h ../common/stab.h
sysprocs.o: ../common/csg.h ../common/utilities.h ../common/fold.h
sysprocs.o: ../pascl/globals1.i ../pascl/glob1const.i ../pascl/glob1type.i
sysprocs.o: ../pascl/glob1var.i ../pascl/symtab.h ../pascl/sem.h
sysprocs.o: ../pascl/semutil.h ../pascl/initialize.h ../pascl/decls.h
sysprocs.o: ../pascl/p1m2.h ../pascl/pascal_opc.i ../pascl/sysprocs.h
_common_i.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
_common_i.o: ../common/trees.i ../common/stab.h ../common/utilities.h
_common_i.o: ../common/_common_i.h
commonalloc.o: ../common/globals.ci ../common/_strings.ch ../common/symtab.ci
commonalloc.o: ../common/trees.ci ../common/strtab.h
csg.o: ../common/csg.def ../common/globals.ci ../common/_strings.ch
csg.o: ../common/symtab.ci ../common/trees.ci ../common/csg.i
csg.o: ../common/opcode.i
dumpsym.o: ../common/stab.h ../common/symtab.ci
fold.o: ../common/globals.ci ../common/_strings.ch ../common/symtab.ci
fold.o: ../common/trees.ci ../common/csg.def ../common/hdg.def
fold.o: ../common/csg.i ../common/opcode.i
stab.o: ../common/stab.h
utilities.o: ../common/csg.def ../common/globals.i ../common/_strings.h
utilities.o: ../common/symtab.i ../common/trees.i ../common/csg.i
utilities.o: ../common/opcode.i ../common/_shifts.h ../common/csg.h
utilities.o: ../common/utilities.h
genc.o: ../common/csg.def ../common/hdg.def ../common/globals.i
genc.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
genc.o: ../common/csg.i ../common/opcode.i ../common/strtab.h
genc.o: ../common/utilities.h ../common/_shifts.h ../common/dumptree.h
genc_util.o: ../common/opcode.i ../common/globals.ci ../common/_strings.ch
genc_util.o: ../common/symtab.ci ../common/trees.ci ../common/stab.h
genc_util.o: ../libpc/h00vars.h ../libpc/whoami.h
genc_typ.o: ../common/csg.def ../common/globals.i ../common/_strings.h
genc_typ.o: ../common/symtab.i ../common/trees.i ../common/csg.i
genc_typ.o: ../common/opcode.i ../common/strtab.h ../common/utilities.h
genc_typ.o: ../common/_shifts.h ../common/dumptree.h
dump_hdg.o: ../common/csg.def ../common/globals.i ../common/_strings.h
dump_hdg.o: ../common/symtab.i ../common/trees.i ../common/csg.i
dump_hdg.o: ../common/opcode.i ../common/strtab.h ../common/utilities.h
dump_hdg.o: ../common/_shifts.h ../common/dumptree.h
_optimizer_i.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
_optimizer_i.o: ../common/trees.i ../optimizer/gl_decls.i ../common/opcode.i
_optimizer_i.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
_optimizer_i.o: ../optimizer/gl_vars.i ../optimizer/optdriver.h
_optimizer_i.o: ../optimizer/optm2.h ../optimizer/_optimizer_i.h
optdriver.o: ../common/csg.def ../common/globals.i ../common/_strings.h
optdriver.o: ../common/symtab.i ../common/trees.i ../common/csg.i
optdriver.o: ../common/_shifts.h ../common/utilities.h ../common/dumptree.h
optdriver.o: ../optimizer/gl_decls.i ../common/opcode.i
optdriver.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
optdriver.o: ../optimizer/gl_vars.i ../optimizer/set_util.h
optdriver.o: ../optimizer/temp_util.h ../optimizer/alloc_comdef.i
optdriver.o: ../optimizer/optm1.h ../optimizer/optm9.h
optdriver.o: ../optimizer/optdriver.h
optm1.o: ../common/csg.def ../common/hdg.def ../common/globals.i
optm1.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm1.o: ../optimizer/gl_decls.i ../common/opcode.i ../optimizer/gl_consts.i
optm1.o: ../optimizer/gl_types.i ../optimizer/gl_vars.i ../common/csg.i
optm1.o: ../common/csg.h ../common/_shifts.h ../common/utilities.h
optm1.o: ../optimizer/set_util.h ../optimizer/temp_util.h
optm1.o: ../optimizer/optm1.h
optm15.o: ../common/csg.def ../optimizer/more_csg.def
optm15.o: ../optimizer/opt_symtab.def ../common/globals.i
optm15.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm15.o: ../common/csg.i ../common/_shifts.h ../common/csg.h
optm15.o: ../common/utilities.h ../optimizer/gl_decls.i ../common/opcode.i
optm15.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
optm15.o: ../optimizer/gl_vars.i ../optimizer/optm1.h ../optimizer/optm2.h
optm15.o: ../optimizer/optm5.h ../optimizer/optm12.h ../optimizer/set_util.h
optm15.o: ../optimizer/temp_util.h ../optimizer/optm15.h
optm2.o: ../common/csg.def ../optimizer/more_csg.def ../common/globals.i
optm2.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm2.o: ../common/csg.i ../common/_shifts.h ../common/utilities.h
optm2.o: ../optimizer/gl_decls.i ../common/opcode.i ../optimizer/gl_consts.i
optm2.o: ../optimizer/gl_types.i ../optimizer/gl_vars.i ../optimizer/optm1.h
optm2.o: ../optimizer/set_util.h ../optimizer/optm2.h
optm3.o: ../common/csg.def ../optimizer/more_csg.def ../common/globals.i
optm3.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm3.o: ../common/csg.i ../common/_shifts.h ../optimizer/gl_decls.i
optm3.o: ../common/opcode.i ../optimizer/gl_consts.i ../optimizer/gl_types.i
optm3.o: ../optimizer/gl_vars.i ../optimizer/optm1.h ../optimizer/optm3.h
optm5.o: ../common/csg.def ../optimizer/more_csg.def ../common/globals.i
optm5.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm5.o: ../common/csg.i ../common/_shifts.h ../common/utilities.h
optm5.o: ../optimizer/gl_decls.i ../common/opcode.i ../optimizer/gl_consts.i
optm5.o: ../optimizer/gl_types.i ../optimizer/gl_vars.i ../optimizer/optm1.h
optm5.o: ../optimizer/optm2.h ../optimizer/optm3.h ../optimizer/set_util.h
optm5.o: ../optimizer/optm5.h
optm6.o: ../common/csg.def ../common/hdg.def ../optimizer/more_csg.def
optm6.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
optm6.o: ../common/trees.i ../common/csg.i ../common/csg.h
optm6.o: ../common/_shifts.h ../common/utilities.h ../optimizer/gl_decls.i
optm6.o: ../common/opcode.i ../optimizer/gl_consts.i ../optimizer/gl_types.i
optm6.o: ../optimizer/gl_vars.i ../optimizer/optm1.h ../optimizer/optm2.h
optm6.o: ../optimizer/optm5.h ../optimizer/set_util.h
optm6.o: ../optimizer/temp_util.h ../optimizer/optm6.h
optm7.o: ../common/csg.def ../common/globals.i ../common/_strings.h
optm7.o: ../common/symtab.i ../common/trees.i ../common/csg.i
optm7.o: ../common/_shifts.h ../optimizer/gl_decls.i ../common/opcode.i
optm7.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
optm7.o: ../optimizer/gl_vars.i ../common/utilities.h ../optimizer/optm7.h
optm8.o: ../common/csg.def ../common/globals.i ../common/_strings.h
optm8.o: ../common/symtab.i ../common/trees.i ../common/csg.i ../common/csg.h
optm8.o: ../common/_shifts.h ../optimizer/gl_decls.i ../common/opcode.i
optm8.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
optm8.o: ../optimizer/gl_vars.i ../optimizer/optm5.h ../optimizer/optm8.h
optm9.o: ../common/csg.def ../optimizer/more_csg.def ../common/globals.i
optm9.o: ../common/_strings.h ../common/symtab.i ../common/trees.i
optm9.o: ../common/csg.i ../common/fold.h ../common/_shifts.h
optm9.o: ../optimizer/gl_decls.i ../common/opcode.i ../optimizer/gl_consts.i
optm9.o: ../optimizer/gl_types.i ../optimizer/gl_vars.i ../optimizer/optm1.h
optm9.o: ../optimizer/optm2.h ../optimizer/optm6.h ../optimizer/optm7.h
optm9.o: ../optimizer/optm8.h ../optimizer/optm11.h ../optimizer/optm12.h
optm9.o: ../optimizer/optm15.h ../optimizer/temp_util.h ../optimizer/optm9.h
set_util.o: ../common/symtab.ci ../common/_strings.ch
temp_util.o: ../common/globals.i ../common/_strings.h ../common/symtab.i
temp_util.o: ../common/trees.i ../common/utilities.h ../common/csg.i
temp_util.o: ../optimizer/gl_decls.i ../common/opcode.i
temp_util.o: ../optimizer/gl_consts.i ../optimizer/gl_types.i
temp_util.o: ../optimizer/gl_vars.i ../optimizer/set_util.h
temp_util.o: ../optimizer/alloc_comdef.i ../optimizer/temp_util.h
yycopy.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yycosts.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yyerror.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../common/globals.ci
yyerror.o: ../common/_strings.ch ../common/symtab.ci ../common/trees.ci
yyget.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../common/globals.ci
yyget.o: ../common/_strings.ch ../common/symtab.ci ../common/trees.ci
yyget.o: ../common/opcode.i ../pascl/globals1.ci ../pascl/glob1const.ci
yyget.o: ../pascl/glob1type.ci ../pascl/glob1var.ci ../common/stab.h
yylex.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../pcomp/tokenstrings.c
yylex.o: ../common/opcode.i ../common/globals.ci ../common/_strings.ch
yylex.o: ../common/symtab.ci ../common/trees.ci ../common/stab.h
yylex.o: ../pascl/globals1.ci ../pascl/glob1const.ci ../pascl/glob1type.ci
yylex.o: ../pascl/glob1var.ci ../pascl/pascalalloc.h
yyoptions.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yypanic.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yyparse.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../common/globals.ci
yyparse.o: ../common/_strings.ch ../common/symtab.ci ../common/trees.ci
yyparse.o: ../pascl/globals1.ci ../pascl/glob1const.ci ../pascl/glob1type.ci
yyparse.o: ../pascl/glob1var.ci
yyprint.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../common/stab.h
yyput.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yyrecover.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
yyseman.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h
subr.o: devconfig.h ../pgram/0.h
error.o: ../pgram/0.h ../pgram/yy.h ../pcomp/y.tab.h ../common/globals.ci
error.o: ../common/_strings.ch ../common/symtab.ci ../common/trees.ci
