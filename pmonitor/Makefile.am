AUTOMAKE_OPTIONS = foreign

PACKAGE = pmonitor

# headers go only under $(includedir)/pmonitor/ (pkgincludedir), used as
# #include <pmonitor/pmonitor.h> - previously they were also installed flat
# into $(includedir) via include_HEADERS
pkginclude_HEADERS = \
  pmonitor.h \
  pmonstate.h \
  pMutex.h


LINKFILE = pmonitorLinkDef.h

noinst_HEADERS = $(LINKFILE)

#BUILT_SOURCES = pmonitor_Dict.C

#ROOTCINT =  $(ROOTSYS)/bin/rootcint 
ROOTCINT =  rootcint 

AM_CPPFLAGS =  -Idict-include -I$(includedir) -isystem@ROOTINC@ @ROOTCFLAGS@

lib_LTLIBRARIES = libpmonitor.la

LDFLAGS = -Wl,--no-as-needed 

# NOTE: previously gated "if ! MAKEROOT6" (ROOT5 only), same stale-gap
# pattern as eventlibraries/Makefile.am - see that file's fix for the
# full explanation. Also, configure.ac's MAKEROOT6 test had a broken
# awk syntax ($1>=6. is a syntax error) that made the test always fail
# and MAKEROOT6 always evaluate false, which accidentally took this
# branch anyway on ROOT6 - fixed separately in configure.ac, so this
# guard is no longer needed for the right reason either.
ROOT5_DICTS = \
  pmonitor_Dict.C

libpmonitor_la_SOURCES = \
  $(ROOT5_DICTS) \
  pmonitor.cc \
  pmonitor.h \
  pmonstate.h \
  pMutex.cc


if FROG

libpmonitor_la_LIBADD = \
  -L$(libdir) \
  -L$(ONLINE_MAIN)/lib \
  -lEvent -lNoRootEvent -lmessage \
  $(ROOTLIBS) -lThread -lpthread \
  -L$(OFFLINE_MAIN)/lib 

else


libpmonitor_la_LIBADD = \
  -L$(libdir) \
  -L$(ONLINE_MAIN)/lib \
  -lEvent -lNoRootEvent -lmessage \
  $(ROOTLIBS) -lThread -lpthread 

endif

pcmdir = $(libdir)
nobase_dist_pcm_DATA = \
   pmonitor_Dict_rdict.pcm

# The dictionary names its headers as programs include them,
# pmonitor/pmonitor.h, so that ROOT finds them through <prefix>/include
# alone once installed. It reads copies in dict-include/pmonitor for that:
# rootcling records the shortest name under which it finds a header, and a
# link would lead it back to the sources.
dict-include.stamp: pmonitor.h pmonstate.h
	rm -rf dict-include
	mkdir -p dict-include/pmonitor
	cp $(srcdir)/*.h dict-include/pmonitor/
	touch $@

pmonitor_Dict.C: dict-include.stamp pmonitor.h pmonstate.h  $(LINKFILE)
	$(ROOTCINT) -f $@ @CINTDEFS@ -c -Idict-include $(DEFAULT_INCLUDES) -I$(includedir) pmonitor/pmonitor.h pmonitor/pmonstate.h $(srcdir)/$(LINKFILE)

bin_SCRIPTS = writePmonProject.sh writePmonProject.pl


# get the dependency for the pcm files
%_Dict_rdict.pcm: %_Dict.C ;


# clean cache dir on Solaris 5.8
clean-local:
	rm -rf SunWS_cache
	rm -f *Dict* $(BUILT_SOURCES) *.pcm
	rm -rf dict-include dict-include.stamp

