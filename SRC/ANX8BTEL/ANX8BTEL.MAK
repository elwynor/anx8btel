###############################################################################
#####          This makefile generates ANX8BTEL.DLL for Worldgroup 3.2    #####
###############################################################################
!include $(WGDEV)\src\gcrules.mak

.path.cpp = .

DLLLIB =            \
     $(DLLLIB)      \
     wgserver.lib   \
     galgsbl.lib

OBJFILES =                       \
     ${TEMPDIR}\ANX8BTEL.obj     \
     ${TEMPDIR}\E8_SET.obj       \
     ${TEMPDIR}\E8_TLC.obj       \
     ${TEMPDIR}\E8_UTIL.obj

anx8btel.dll:         \
     $(GCBUILD)     \
     $(OBJFILES)    \
     $(DLLLIB)      \
     $(DEFILE)
     $(LINK) $(LIBCMD) @&&|
$(PRODLL) ${MATHDLL} $(OBJFILES)
$(RUNDIR)\$&
$(RUNDIR)\$&
$(DLLLIB) $(LINKDLL)
$(DEFILE)
|
